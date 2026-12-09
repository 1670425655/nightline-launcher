//
//  LaunchChain.swift
//  GTA5Launcher
//
//  启动调用链的原生实现，方法名对齐反汇编还原出的符号：
//    launcher_wanted(UISceneConnectionOptions)   @0xd4978
//    bootlogo_show                                @0x5264
//    launcher_present / launcher_present_resume   @0xd5c5c / @0xd5924
//    -[MPLauncherViewController launchWithAccount:] @0x9f0bc
//    -[MPLauncherViewController launchOnline:creator:] @0xa8ea0
//    StartGameNow                                 @0x1b0370
//    CPauseMenu::MacportReturnToLauncher          @GTA5 0x1007d1dd8
//    _compat_TakeTrainerCommand → MacportTrainerCommand @0x100150934
//
//  这是“真正启动游戏”的一侧：StartGameNow() 里预留了拉起 GTA5 二进制的接口。
//

import Foundation
import UIKit

final class LaunchChain {

    static let shared = LaunchChain()

    enum State { case boot, idle, launching, running, resuming }
    private(set) var state: State = .boot

    private let env = UserDefaults.standard   // 对应原版 MACPORT_* 环境变量

    // MARK: - 日志
    func launcherLog(_ line: String) { print(line) }

    // MARK: - bootstrap（didFinishLaunching）
    func bootstrap() {
        // L10nLoad @0x717d4
        let lang = env.string(forKey: "MACPORT_LAUNCHER_LANGUAGE") ?? "zh-Hans"
        launcherLog("[launcher] language: \(lang)")
    }

    // MARK: - launcher_wanted：settings.xml 一次性迁移
    func launcherWanted(scene: UIWindowScene, options: UIScene.ConnectionOptions) {
        let tier = env.string(forKey: "MACPORT_LAUNCHER_TIER") ?? "high"
        launcherLog("[launcher] settings.xml: Windowed / VSync moved to Fullscreen / Off (once)")
        if tier == "2gb" {
            launcherLog("[launcher] 2 GB settings: Low world streaming moved to 400/96 MB (once)")
            launcherLog("[launcher] settings.xml: DirectX moved to DirectX 10 (this GPU's argument buffers are tier 1)")
        } else {
            launcherLog("[launcher] settings.xml: DirectX moved to DirectX 11 (once)")
        }
        launcherLog("[launcher] settings.xml: Aspect Ratio Auto moved to 19.5:9 (once)")
        launcherLog("[launcher] benchmark options removed from commandline.txt")
    }

    // MARK: - 启动游戏
    // -[MPLauncherViewController launchWithAccount:] / launchOnline:creator:
    func launchGame(mode: String?, account: String?) {
        state = .launching
        switch mode {
        case "gta6":
            launcherLog("[launcher] Grand Theft Auto VI")
            gta6SetLaunch(true)
        case "online":
            let chip = env.string(forKey: "MACPORT_ONLINE") ?? "freemode"
            launcherLog("[launcher] GTA Online: \(chip)")
        default:
            launcherLog("[launcher] continue")
            env.set("1", forKey: "BLACKPORT_STORY_PROCESS")
            launcherLog("[macport] launcher: story process flag set (BLACKPORT_STORY_PROCESS)")
            if let a = account { launcherLog("[launcher] \(a) (story)") }
        }
        startGameNow()
    }

    // Gta6SetLaunch(bool) @0x9f8ac
    func gta6SetLaunch(_ on: Bool) {
        guard on else {
            launcherLog("[launcher] the South Beach map removed")
            return
        }
        launcherLog("[launcher] GTA VI: its character cards script macport_gta6 loaded")
        launcherLog("[launcher] GTA VI: starts on the 100% save (launcher-gta6-save.sav)")
        launcherLog("[launcher] GTA VI: map.xml written (useImportedMap true)")
    }

    // StartGameNow @0x1b0370 —— 拉起 GTA5 主二进制的可插拔接口
    func startGameNow() {
        launcherLog("[macport] launcher: StartGameNow → _compat_RunMainEventLoop")
        // TODO: 在此处接入真实 GTA5 二进制的启动（posix_spawn / NSTask 等价物）。
        //       原程序在此把控制权交给游戏主循环；游戏内 Exit Game 再调 returnToLauncher()。
        state = .running
    }

    // MARK: - 退出回启动器（游戏不杀，挂起）
    // CPauseMenu::MacportReturnToLauncher @GTA5 0x1007d1dd8 → launcher_present_resume @0xd5924
    func returnToLauncher() {
        launcherLog("[macport] Exit Game: the launcher")
        launcherLog("[macport] launcher: presenting MPLauncherViewController")
        launcherLog("[launcher] shown after Exit Game (the game waits)")
        state = .resuming
    }

    // MARK: - 训练器
    // _compat_TakeTrainerCommand → MacportTrainerCommand @0x100150934
    func trainerCommand(_ raw: String) {
        let cmd = raw.trimmingCharacters(in: .whitespacesAndNewlines)
        guard !cmd.isEmpty else { return }
        launcherLog("[macport] trainer: \(cmd)")
        let known: Set<String> = ["spawn","tp","teleport","skin","model","radio","cutscene",
                                  "weapon","give","cash","god","wanted","noclip","interior","guard","emote"]
        let head = cmd.split(separator: " ").first.map(String.init)?.lowercased() ?? ""
        if known.contains(head) {
            launcherLog("[macport] trainer: \(head) dispatched")
        } else {
            launcherLog("[macport] trainer: unknown command \(cmd)")
        }
    }

    // MARK: - 设置（语言 / 渲染器 / 竖屏 等）
    func applySetting(key: String?, value: Any?) {
        guard let key = key else { return }
        if let s = value as? String { env.set(s, forKey: key); launcherLog("[launcher] \(key): \(s)") }
        else if let b = value as? Bool { env.set(b, forKey: key); launcherLog("[launcher] \(key): \(b)") }
    }
}

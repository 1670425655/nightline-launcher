//
//  AppDelegate.swift
//  GTA5Launcher
//
//  还原自 libgtacompat.dylib：UIApplicationMain 入口。
//  场景连接由 SceneDelegate 处理，对齐原版 launcher_wanted(UISceneConnectionOptions)。
//

import UIKit

@main
class AppDelegate: UIResponder, UIApplicationDelegate {

    func application(_ application: UIApplication,
                     didFinishLaunchingWithOptions launchOptions: [UIApplication.LaunchOptionsKey: Any]?) -> Bool {
        // 原版在 didFinishLaunching 里完成 L10n 预加载与早期环境读取。
        LaunchChain.shared.bootstrap()
        return true
    }

    // MARK: UISceneSession Lifecycle
    func application(_ application: UIApplication,
                     configurationForConnecting connectingSceneSession: UISceneSession,
                     options: UIScene.ConnectionOptions) -> UISceneConfiguration {
        return UISceneConfiguration(name: "Default Configuration", sessionRole: connectingSceneSession.role)
    }
}

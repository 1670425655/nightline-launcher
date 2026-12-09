//
//  MPLauncherViewController.swift
//  GTA5Launcher
//
//  还原自 -[MPLauncherViewController]（libgtacompat.dylib，UIKit）。
//  这里用 WKWebView 承载已验证的启动器 UI（web/index.html），
//  并通过 message bridge 把启动调用链事件交给原生 LaunchChain 处理。
//

import UIKit
import WebKit

final class MPLauncherViewController: UIViewController, WKScriptMessageHandler {

    private var webView: WKWebView!

    override func viewDidLoad() {
        super.viewDidLoad()
        view.backgroundColor = .black
        setupWebView()
        loadLauncher()
    }

    private func setupWebView() {
        let config = WKWebViewConfiguration()
        config.preferences.javaScriptEnabled = true
        // 允许从 app bundle 加载本地 html/css/js/json
        config.preferences.setValue(true, forKey: "allowFileAccessFromFileURLs")

        // 启动器 → 原生 的桥：消息名 "launcher"
        config.userContentController.add(self, name: "launcher")

        webView = WKWebView(frame: view.bounds, configuration: config)
        webView.autoresizingMask = [.flexibleWidth, .flexibleHeight]
        webView.scrollView.bounces = false
        webView.isOpaque = false
        webView.backgroundColor = .black
        view.addSubview(webView)
    }

    private func loadLauncher() {
        // web/ 目录作为资源打包进 app bundle
        guard let webDir = Bundle.main.resourceURL?.appendingPathComponent("web", isDirectory: true),
              let indexURL = Bundle.main.url(forResource: "index", withExtension: "html", subdirectory: "web") else {
            LaunchChain.shared.launcherLog("[launcher] web bundle missing")
            return
        }
        // loadFileURL 允许相对路径加载 styles.css / app.js / data/*
        webView.loadFileURL(indexURL, allowingReadAccessTo: webDir)
    }

    // MARK: - WKScriptMessageHandler
    // 消息体：{ type: "start"|"return"|"command"|"setting"|"ready", ... }
    func userContentController(_ userContentController: WKUserContentController, didReceive message: WKScriptMessage) {
        guard message.name == "launcher",
              let body = message.body as? [String: Any],
              let type = body["type"] as? String else { return }

        let chain = LaunchChain.shared
        switch type {
        case "ready":
            chain.launcherLog("[launcher] web ready")
        case "start":
            // -[MPLauncherViewController launchWithAccount:] / launchOnline:creator:
            chain.launchGame(mode: body["mode"] as? String, account: body["account"] as? String)
        case "return":
            // CPauseMenu::MacportReturnToLauncher → launcher_present_resume
            chain.returnToLauncher()
        case "command":
            // _compat_TakeTrainerCommand → MacportTrainerCommand
            chain.trainerCommand(body["command"] as? String ?? "")
        case "setting":
            chain.applySetting(key: body["key"] as? String, value: body["value"])
        default:
            break
        }
    }
}

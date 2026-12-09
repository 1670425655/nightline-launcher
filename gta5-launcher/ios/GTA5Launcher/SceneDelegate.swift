//
//  SceneDelegate.swift
//  GTA5Launcher
//
//  还原自 launcher_wanted(UISceneConnectionOptions) @libgtacompat 0xd4978。
//  场景连接时执行 settings.xml 一次性迁移，然后 present MPLauncherViewController。
//

import UIKit

class SceneDelegate: UIResponder, UIWindowSceneDelegate {

    var window: UIWindow?

    func scene(_ scene: UIScene,
               willConnectTo session: UISceneSession,
               options connectionOptions: UIScene.ConnectionOptions) {
        guard let windowScene = (scene as? UIWindowScene) else { return }

        let window = UIWindow(windowScene: windowScene)
        self.window = window

        // launcher_wanted：图形设置一次性迁移（DX 版本 / 2GB 档位 / 竖屏 / 全屏）
        LaunchChain.shared.launcherWanted(scene: windowScene, options: connectionOptions)

        // launcher_present：弹出 MPLauncherViewController
        let vc = MPLauncherViewController()
        let nav = UINavigationController(rootViewController: vc)
        nav.setNavigationBarHidden(true, animated: false)
        window.rootViewController = nav
        window.makeKeyAndVisible()

        LaunchChain.shared.launcherLog("[launcher] shown")
    }

    func sceneDidDisconnect(_ scene: UIScene) {}
    func sceneDidBecomeActive(_ scene: UIScene) {}
    func sceneWillResignActive(_ scene: UIScene) {}
    func sceneDidEnterBackground(_ scene: UIScene) {}
    func sceneWillEnterForeground(_ scene: UIScene) {}
}

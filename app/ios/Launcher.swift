// NIGHTLINE — GTA V Launcher for iOS
// Native SwiftUI launcher UI: NIGHTLINE
// Engine: Muguet by Constantin Clerc (c22dev) — GPL-3.0-or-later
// iOS rebuild base: https://github.com/iOSVNNews/muguet-ios-build
//
// Every engine bridge (`muguet_*` C symbols) and the config.json schema are
// kept byte-for-byte compatible with the Muguet iOS engine.

import SwiftUI
import UIKit
import UniformTypeIdentifiers

let configURL = FileManager.default.urls(for: .documentDirectory, in: .userDomainMask)[0]
    .appendingPathComponent("config.json")

// MARK: - 本地化 / Localisation

final class L10n: ObservableObject {
    static let shared = L10n()

    @Published var lang: String {
        didSet { UserDefaults.standard.set(lang, forKey: "nl.lang") }
    }

    init() {
        if let saved = UserDefaults.standard.string(forKey: "nl.lang"), saved == "zh" || saved == "en" {
            lang = saved
        } else {
            let pref = Locale.preferredLanguages.first ?? "en"
            lang = pref.lowercased().hasPrefix("zh") ? "zh" : "en"
        }
    }

    var isZh: Bool { lang == "zh" }

    func t(_ zh: String, _ en: String) -> String { isZh ? zh : en }

    func toggle() { lang = isZh ? "en" : "zh" }
}

// MARK: - 设计令牌 / Palette

enum NL {
    static let ink = Color(red: 5 / 255, green: 7 / 255, blue: 10 / 255)
    static let ink2 = Color(red: 10 / 255, green: 14 / 255, blue: 19 / 255)
    static let ink3 = Color(red: 16 / 255, green: 22 / 255, blue: 29 / 255)
    static let paper = Color(red: 234 / 255, green: 240 / 255, blue: 232 / 255)
    static let muted = Color(red: 120 / 255, green: 135 / 255, blue: 143 / 255)
    static let muted2 = Color(red: 77 / 255, green: 91 / 255, blue: 99 / 255)
    static let acid = Color(red: 216 / 255, green: 255 / 255, blue: 62 / 255)
    static let amber = Color(red: 255 / 255, green: 180 / 255, blue: 87 / 255)
    static let ice = Color(red: 90 / 255, green: 210 / 255, blue: 198 / 255)
    static let danger = Color(red: 255 / 255, green: 107 / 255, blue: 90 / 255)
    static let line = Color.white.opacity(0.09)
    static let line2 = Color.white.opacity(0.22)
    static let acidDim = Color(red: 216 / 255, green: 255 / 255, blue: 62 / 255).opacity(0.14)

    static let mono = Font.system(size: 10, weight: .bold, design: .monospaced)
    static let heavy = Font.system(size: 16, weight: .heavy, design: .default)
}

let nlAppVersion: String = (Bundle.main.object(forInfoDictionaryKey: "CFBundleShortVersionString") as? String) ?? "1.0"

final class Settings: ObservableObject {
    @Published var mode = 2
    @Published var scale = 0.5
    @Published var fps = 60
    @Published var textures = 0
    @Published var touch = 1.5
    @Published var aimSensitivity = 0.8
    @Published var aimMode = "toggle"
    @Published var fireAim = true
    @Published var mute = false
    @Published var multiplayer = false
    @Published var host = false
    @Published var server = "18.143.103.253"
    @Published var name = "Player" + String(Int.random(in: 100...999))
    @Published var roomDigits = String(Int.random(in: 1000...9999))
    @Published var joinCode = ""
    @Published var roomPass = ""
    @Published var roomMode = "create" // "create", "join", "public", "lan"
    @Published var pvp = false
    @Published var promotionSync = false
    @Published var deepOptimization = false
    @Published var maxPlayers = 32

    // Granular GTA V Graphics Options
    @Published var shadowQuality = 1 // 1: Normal, 2: High, 3: Very High
    @Published var shadowDistance = 1.0 // 0.5: Short, 1.0: Normal, 1.5: Far
    @Published var reflectionQuality = 1 // 1: Normal, 2: High, 3: Very High
    @Published var grassQuality = 0 // 0: Normal, 1: High, 2: Very High
    @Published var waterQuality = 0 // 0: Normal, 1: High, 2: Very High
    @Published var particleQuality = 0 // 0: Normal, 1: High, 2: Very High
    @Published var postFx = 0 // 0: Normal, 1: High, 2: Very High
    @Published var anisotropicFiltering = 0 // 0: Off, 4: x4, 8: x8, 16: x16
    @Published var fxaa = true // true / false
    @Published var cityDensity = 0.5 // 0.0: Empty, 0.5: Medium, 1.0: Dense
    @Published var pedDensity = 0.5 // 0.0: Low, 0.5: Medium, 1.0: High
    @Published var distanceScaling = 0.0 // -0.5: Potato, 0.0: Normal, 0.5: Extended

    @Published var buttonScale = 1.0
    @Published var buttonOffsetX = 0.0
    @Published var buttonOffsetY = 0.0
    @Published var buttonOpacity = 0.22
    @Published var stickOffsetX = 0.0
    @Published var stickOffsetY = 0.0
    @Published var customButtons: [Int: [Double]] = [:]
    var extra: [String: Any] = [:]

    func apply120FpsBoost() {
        fps = 120
        scale = 0.5
        textures = 0
        shadowQuality = 1
        shadowDistance = 0.5
        reflectionQuality = 1
        grassQuality = 0
        waterQuality = 0
        particleQuality = 0
        postFx = 0
        anisotropicFiltering = 0
        fxaa = true
        cityDensity = 0.0
        pedDensity = 0.0
        distanceScaling = -0.5
        deepOptimization = true
        promotionSync = true
        do { try save() } catch {}
        muguet_reload_settings()
    }

    func applyLowRamMode() {
        fps = 30
        scale = 0.35
        textures = 0
        shadowQuality = 1
        shadowDistance = 0.5
        reflectionQuality = 1
        grassQuality = 0
        waterQuality = 0
        particleQuality = 0
        postFx = 0
        anisotropicFiltering = 0
        fxaa = false
        cityDensity = 0.0
        pedDensity = 0.0
        distanceScaling = -0.5
        deepOptimization = true
        promotionSync = false
        do { try save() } catch {}
        _ = muguet_apply_low_ram_preset()
        muguet_reload_settings()
    }

    func applyBalancedPreset() {
        fps = 60
        scale = 0.5
        textures = 1
        shadowQuality = 1
        shadowDistance = 1.0
        reflectionQuality = 1
        grassQuality = 0
        waterQuality = 0
        particleQuality = 0
        postFx = 0
        anisotropicFiltering = 0
        fxaa = true
        cityDensity = 0.5
        pedDensity = 0.5
        distanceScaling = 0.0
        deepOptimization = false
        promotionSync = false
        do { try save() } catch {}
        muguet_reload_settings()
    }

    var formattedCreateCode: String {
        let m = mode == 1 ? "S" : "B"
        let p = pvp ? "X" : "P"
        return "\(m)\(p)-\(roomDigits)"
    }

    init() {
        guard let data = try? Data(contentsOf: configURL),
              let json = try? JSONSerialization.jsonObject(with: data) as? [String: Any] else { return }
        extra = json
        if let v = json["start_mode"] as? Int, (1...2).contains(v) { mode = v }
        if let v = json["scale"] as? Double { scale = v }
        if let v = json["fps_limit"] as? Int, [30, 60, 120].contains(v) { fps = v }
        if let v = json["max_players"] as? Int, [16, 32, 64].contains(v) { maxPlayers = v }
        if let v = json["texture_quality"] as? Int, (0...2).contains(v) { textures = v }
        if let v = json["touch_sensitivity"] as? Double { touch = max(0.1, min(10.0, v)) }
        if let v = json["aim_sensitivity"] as? Double { aimSensitivity = max(0.1, min(5.0, v)) }
        if let v = json["aim_mode"] as? String, ["toggle", "hold"].contains(v) { aimMode = v }
        if let v = json["fire_aim"] as? Bool { fireAim = v }
        if let v = json["mute"] as? Bool { mute = v }
        if let v = json["multiplayer"] as? Bool { multiplayer = v }
        if let v = json["host"] as? Bool { host = v }
        if let v = json["server"] as? String, !v.trimmingCharacters(in: .whitespaces).isEmpty { server = v }
        if let v = json["room_digits"] as? String, !v.trimmingCharacters(in: .whitespaces).isEmpty {
            roomDigits = v
        } else if let v = json["room"] as? String {
            let digits = v.filter { $0.isNumber }
            if !digits.isEmpty { roomDigits = String(digits.prefix(4)) }
        }
        if let v = json["join_code"] as? String { joinCode = v }
        if let v = json["room_pass"] as? String { roomPass = v }
        if let v = json["room_mode"] as? String, ["create", "join", "public", "lan"].contains(v) { roomMode = v }
        if let v = json["pvp"] as? Bool { pvp = v }
        if let v = json["promotion_sync"] as? Bool { promotionSync = v }
        if let v = json["deep_optimization"] as? Bool { deepOptimization = v }
        if let v = json["shadow_quality"] as? Int, (1...3).contains(v) { shadowQuality = v }
        if let v = json["shadow_distance"] as? Double { shadowDistance = max(0.5, min(2.0, v)) }
        if let v = json["reflection_quality"] as? Int, (1...3).contains(v) { reflectionQuality = v }
        if let v = json["grass_quality"] as? Int, (0...2).contains(v) { grassQuality = v }
        if let v = json["water_quality"] as? Int, (0...2).contains(v) { waterQuality = v }
        if let v = json["particle_quality"] as? Int, (0...2).contains(v) { particleQuality = v }
        if let v = json["postfx"] as? Int, (0...2).contains(v) { postFx = v }
        if let v = json["anisotropic_filtering"] as? Int, [0, 2, 4, 8, 16].contains(v) { anisotropicFiltering = v }
        if let v = json["fxaa"] as? Bool { fxaa = v }
        if let v = json["city_density"] as? Double { cityDensity = max(0.0, min(1.0, v)) }
        if let v = json["ped_density"] as? Double { pedDensity = max(0.0, min(1.0, v)) }
        if let v = json["distance_scaling"] as? Double { distanceScaling = max(-0.5, min(1.0, v)) }
        if let v = json["button_scale"] as? Double { buttonScale = max(0.6, min(2.0, v)) }
        if let v = json["button_offset_x"] as? Double { buttonOffsetX = max(-150.0, min(150.0, v)) }
        if let v = json["button_offset_y"] as? Double { buttonOffsetY = max(-150.0, min(150.0, v)) }
        if let v = json["button_opacity"] as? Double { buttonOpacity = max(0.1, min(0.9, v)) }
        if let v = json["stick_offset_x"] as? Double { stickOffsetX = max(-100.0, min(150.0, v)) }
        if let v = json["stick_offset_y"] as? Double { stickOffsetY = max(-100.0, min(150.0, v)) }
        if let v = json["player_name"] as? String, !v.trimmingCharacters(in: .whitespaces).isEmpty && v != "iPhone" && v != "iPad" {
            name = v
        }
        if let dict = json["custom_buttons"] as? [String: [Double]] {
            for (k, v) in dict {
                if let idx = Int(k), v.count >= 3 {
                    customButtons[idx] = v
                }
            }
        }
        applyCustomLayout()
    }

    func parseJoinCode(_ code: String) {
        let clean = code.trimmingCharacters(in: .whitespaces).uppercased()
        if clean.hasPrefix("S") {
            mode = 1
        } else if clean.hasPrefix("B") {
            mode = 2
        }
        if clean.contains("X") {
            pvp = true
        } else if clean.contains("P") {
            pvp = false
        }
    }

    func save() throws {
        var json = extra
        let srv = server.trimmingCharacters(in: .whitespaces)
        json["server"] = srv.isEmpty ? "18.143.103.253" : srv
        json["multiplayer"] = multiplayer
        json["host"] = (roomMode == "lan")
        json["room_mode"] = roomMode
        json["promotion_sync"] = promotionSync
        json["deep_optimization"] = deepOptimization
        json["max_players"] = maxPlayers
        json["room_digits"] = roomDigits
        json["join_code"] = joinCode

        if multiplayer {
            if roomMode == "create" {
                let m = mode == 1 ? "story" : "sandbox"
                let r = pvp ? "pvp" : "peace"
                let rm = "\(m)-\(r)-\(roomDigits)"
                json["room"] = rm
                json["room_pass"] = roomPass.trimmingCharacters(in: .whitespaces)
                json["start_mode"] = mode
                json["pvp"] = pvp
            } else if roomMode == "join" {
                parseJoinCode(joinCode)
                let m = mode == 1 ? "story" : "sandbox"
                let r = pvp ? "pvp" : "peace"
                let digits = joinCode.filter { $0.isNumber }
                let rm = "\(m)-\(r)-\(digits.isEmpty ? "default" : digits)"
                json["room"] = rm
                json["room_pass"] = roomPass.trimmingCharacters(in: .whitespaces)
                json["start_mode"] = mode
                json["pvp"] = pvp
            } else if roomMode == "public" {
                let m = mode == 1 ? "story" : "sandbox"
                json["room"] = "\(m)-public"
                json["room_pass"] = ""
                json["start_mode"] = mode
                json["pvp"] = false
            } else { // lan
                let m = mode == 1 ? "story" : "sandbox"
                json["room"] = "\(m)-lan"
                json["room_pass"] = ""
                json["start_mode"] = mode
                json["pvp"] = pvp
            }
        } else {
            json["start_mode"] = mode
            json["room"] = "default"
            json["room_pass"] = ""
            json["pvp"] = false
        }

        json["scale"] = scale
        json["fps_limit"] = fps
        json["texture_quality"] = textures
        json["shadow_quality"] = shadowQuality
        json["shadow_distance"] = shadowDistance
        json["reflection_quality"] = reflectionQuality
        json["grass_quality"] = grassQuality
        json["water_quality"] = waterQuality
        json["particle_quality"] = particleQuality
        json["postfx"] = postFx
        json["anisotropic_filtering"] = anisotropicFiltering
        json["fxaa"] = fxaa
        json["city_density"] = cityDensity
        json["ped_density"] = pedDensity
        json["distance_scaling"] = distanceScaling
        json["touch_sensitivity"] = (touch * 100).rounded() / 100
        json["aim_sensitivity"] = (aimSensitivity * 100).rounded() / 100
        json["aim_mode"] = aimMode
        json["fire_aim"] = fireAim
        json["mute"] = mute
        json["button_scale"] = (buttonScale * 100).rounded() / 100
        json["button_offset_x"] = (buttonOffsetX * 10).rounded() / 10
        json["button_offset_y"] = (buttonOffsetY * 10).rounded() / 10
        json["button_opacity"] = (buttonOpacity * 100).rounded() / 100
        json["stick_offset_x"] = (stickOffsetX * 10).rounded() / 10
        json["stick_offset_y"] = (stickOffsetY * 10).rounded() / 10
        let nm = name.trimmingCharacters(in: .whitespaces)
        json["player_name"] = nm.isEmpty ? "Player" : nm
        var cbJson: [String: [Double]] = [:]
        for (idx, v) in customButtons {
            cbJson[String(idx)] = v
        }
        json["custom_buttons"] = cbJson
        if json["extra_args"] == nil { json["extra_args"] = [String]() }
        let data = try JSONSerialization.data(withJSONObject: json, options: [.prettyPrinted, .sortedKeys])
        try data.write(to: configURL)
    }

    func resetLayout() {
        buttonScale = 1.0
        buttonOffsetX = 0.0
        buttonOffsetY = 0.0
        buttonOpacity = 0.22
        stickOffsetX = 0.0
        stickOffsetY = 0.0
        customButtons.removeAll()
        muguet_reset_button_layout()
        muguet_apply_button_layout()
    }

    func applyCustomLayout() {
        muguet_reset_button_layout()
        for (idx, v) in customButtons {
            if v.count >= 3 {
                muguet_set_button_layout(UInt32(idx), v[0], v[1], v[2])
            }
        }
        muguet_apply_button_layout()
    }
}

@_silgen_name("muguet_import")
func muguet_import(_ zip: UnsafePointer<CChar>, _ progress: @convention(c) (UInt64, UInt64) -> Void) -> Bool
@_silgen_name("muguet_import_error")
func muguet_import_error() -> UnsafePointer<CChar>?
@_silgen_name("muguet_game_ready")
func muguet_game_ready() -> Bool
@_silgen_name("muguet_has_game_code")
func muguet_has_game_code() -> Bool
@_silgen_name("muguet_reload_settings")
func muguet_reload_settings()
@_silgen_name("muguet_apply_cheat")
func muguet_apply_cheat(_ code: UnsafePointer<CChar>)
@_silgen_name("muguet_is_multiplayer")
func muguet_is_multiplayer() -> Bool
@_silgen_name("muguet_toggle_first_person")
func muguet_toggle_first_person()
@_silgen_name("muguet_set_button_layout")
func muguet_set_button_layout(_ idx: UInt32, _ dx: Double, _ dy: Double, _ scale: Double)
@_silgen_name("muguet_reset_button_layout")
func muguet_reset_button_layout()
@_silgen_name("muguet_apply_button_layout")
func muguet_apply_button_layout()
@_silgen_name("muguet_reset_game_settings")
func muguet_reset_game_settings() -> Bool
@_silgen_name("muguet_apply_low_ram_preset")
func muguet_apply_low_ram_preset() -> Bool

final class Importer: ObservableObject {
    static let shared = Importer()
    @Published var ready = muguet_game_ready()
    @Published var progress: Double?
    @Published var error: String?
    private var lastProgressTime = 0.0

    func run(_ url: URL) {
        error = nil
        progress = 0
        DispatchQueue.global(qos: .userInitiated).async {
            let scoped = url.startAccessingSecurityScopedResource()
            defer { if scoped { url.stopAccessingSecurityScopedResource() } }
            // File providers must finish materializing the selected ZIP before
            // Rust seeks to its central directory at the end of the archive.
            var coordinationError: NSError?
            var ok = false
            NSFileCoordinator(filePresenter: nil).coordinate(readingItemAt: url, options: [], error: &coordinationError) { localURL in
                ok = localURL.path.withCString { muguet_import($0) { done, total in
                    let now = ProcessInfo.processInfo.systemUptime
                    guard done == total || now - Importer.shared.lastProgressTime >= 0.05 else { return }
                    Importer.shared.lastProgressTime = now
                    let p = total > 0 ? Double(done) / Double(total) : 0
                    DispatchQueue.main.async { Importer.shared.progress = p }
                } }
            }
            let message = ok ? nil : coordinationError?.localizedDescription
                ?? muguet_import_error().map { String(cString: $0) } ?? "unknown error"
            DispatchQueue.main.async {
                self.progress = nil
                self.ready = muguet_game_ready()
                if let message { self.error = "Import failed: \(message)" }
            }
        }
    }
}

struct CheatItem: Identifiable {
    let id = UUID()
    let code: String
    let name: String
    let desc: String
    let category: String
}

let CHEAT_CATEGORIES = ["CHARACTER", "VEHICLE", "COMBAT", "WORLD"]

func cheatCategoryTitle(_ cat: String, _ zh: Bool) -> String {
    switch cat {
    case "CHARACTER": return zh ? "角色" : "CHARACTER"
    case "VEHICLE": return zh ? "载具" : "VEHICLE"
    case "COMBAT": return zh ? "战斗" : "COMBAT"
    default: return zh ? "世界" : "WORLD"
    }
}

func localizedCheatItems(_ zh: Bool) -> [CheatItem] {
    func item(_ code: String, _ nz: String, _ ne: String, _ dz: String, _ de: String, _ cat: String) -> CheatItem {
        CheatItem(code: code, name: zh ? nz : ne, desc: zh ? dz : de, category: cat)
    }
    return [
        item("PAINKILLER", "不死 5 分钟", "Invincible 5 min", "5 分钟内免疫所有伤害", "No damage for 5 minutes", "CHARACTER"),
        item("TURTLE", "满血满甲", "Max Health & Armor", "恢复 100% 生命、护甲并修车", "Restore full health, armor and repair vehicle", "CHARACTER"),
        item("TOOLUP", "全部武器", "All Weapons", "获得全部武器与弹药", "Get every weapon with full ammo", "CHARACTER"),
        item("LAWYERUP", "清除通缉", "Clear Wanted", "通缉等级清零", "Reset wanted level to zero", "CHARACTER"),
        item("FUGITIVE", "通缉 +1", "Wanted +1", "通缉等级增加 1 星", "Raise wanted level by one star", "CHARACTER"),
        item("POWERUP", "特殊能力全满", "Full Ability", "充满角色特殊能力条", "Fill the special ability bar", "CHARACTER"),
        item("CATCHME", "超级奔跑", "Fast Run", "大幅提高移动速度", "Run much faster", "CHARACTER"),
        item("GOTGILLS", "超级游泳", "Fast Swim", "大幅提高游泳速度", "Swim much faster", "CHARACTER"),
        item("HOPTOIT", "超级跳跃", "Super Jump", "跳跃高度提升 10 倍", "Jump ten times higher", "CHARACTER"),
        item("SKYDIVE", "获得降落伞", "Parachute", "立即获得降落伞", "Equip a parachute", "CHARACTER"),
        item("LIQUOR", "醉酒模式", "Drunk Mode", "开启醉酒的摇晃效果", "Toggle drunk screen effect", "CHARACTER"),

        item("BUZZOFF", "秃鹰直升机", "Buzzard Attack Chopper", "带导弹与机枪的战斗直升机", "Armed attack helicopter", "VEHICLE"),
        item("COMET", "彗星跑车", "Comet", "经典双门跑车", "Classic sports coupe", "VEHICLE"),
        item("RAPIDGT", "急速 GT", "Rapid GT", "高性能豪华跑车", "High-end sports car", "VEHICLE"),
        item("ROCKET", "PCJ-600 摩托", "PCJ-600", "高速运动摩托", "Fast sport bike", "VEHICLE"),
        item("OFFROAD", "桑切斯越野摩托", "Sanchez", "越野摩托，翻山越岭", "Dirt bike for off-road", "VEHICLE"),
        item("BANDIT", "BMX 小轮车", "BMX", "特技自行车", "Stunt bicycle", "VEHICLE"),
        item("BARNSTORM", "特技飞机", "Stunt Plane", "经典双翼特技飞机", "Classic stunt biplane", "VEHICLE"),
        item("VINEWOOD", "加长礼宾车", "Stretch Limo", "豪华加长轿车", "Luxury stretch limousine", "VEHICLE"),
        item("TRASHED", "垃圾清运车", "Trashmaster", "重型装甲卡车", "Heavy armored garbage truck", "VEHICLE"),
        item("DEATHCAR", "公爵之死", "Duke O'Death", "防弹装甲肌肉车", "Armored muscle car", "VEHICLE"),
        item("BUBBLES", "海怪潜艇", "Kraken Sub", "探索海底的潜艇", "Submersible for the ocean floor", "VEHICLE"),
        item("FLYSPRAY", "除尘者飞机", "Duster", "老式螺旋桨飞机", "Vintage propeller plane", "VEHICLE"),

        item("HOTHANDS", "爆炸拳", "Explosive Punches", "拳头击飞并引爆敌人", "Punches send enemies flying and explode", "COMBAT"),
        item("INCENDIARY", "燃烧弹", "Incendiary Rounds", "子弹点燃目标", "Bullets set targets on fire", "COMBAT"),
        item("HIGHEX", "爆炸弹", "Explosive Ammo", "每发子弹产生爆炸", "Every shot explodes", "COMBAT"),
        item("DEADEYE", "子弹时间瞄准", "Slow-mo Aim", "瞄准时进入慢动作", "Slow time while aiming", "COMBAT"),

        item("SKYFALL", "高空坠落", "Skyfall", "从云层中自由下落", "Freefall from the sky", "WORLD"),
        item("SLOWMO", "全局慢动作", "Slow Motion", "电影感慢动作效果", "Cinematic slow motion", "WORLD"),
        item("FLOATER", "月球重力", "Moon Gravity", "人物与车辆低重力漂浮", "Low gravity for peds and vehicles", "WORLD"),
        item("MAKEITRAIN", "改变天气", "Change Weather", "切换晴、雨、雷暴等天气", "Cycle sunny, rain and storm weather", "WORLD"),
        item("SNOW", "全城飘雪", "Snow", "整张地图下雪", "Snow across the whole map", "WORLD")
    ]
}

struct CheatMenuView: View {
    @Environment(\.dismiss) private var dismiss
    @ObservedObject private var l10n = L10n.shared
    @State private var customCode = ""
    @State private var toastMessage: String?
    let onApply: (String) -> Void

    private var items: [CheatItem] { localizedCheatItems(l10n.isZh) }

    var body: some View {
        ZStack {
            NL.ink.ignoresSafeArea()
            VStack(spacing: 0) {
                HStack {
                    VStack(alignment: .leading, spacing: 2) {
                        Text(l10n.t("作弊码", "CHEAT CODES"))
                            .font(.system(size: 18, weight: .heavy))
                            .foregroundColor(NL.paper)
                            .kerning(1.0)
                        Text(l10n.t("仅离线模式可用", "OFFLINE MODE ONLY"))
                            .font(.system(size: 8, weight: .bold, design: .monospaced))
                            .foregroundColor(NL.muted2)
                            .kerning(1.2)
                    }
                    Spacer()
                    NLSmallButton(title: l10n.t("关闭", "CLOSE"), icon: "xmark", tint: NL.muted) { dismiss() }
                }
                .padding(.horizontal, 16)
                .padding(.vertical, 10)
                .overlay(Rectangle().fill(NL.line).frame(height: 1), alignment: .bottom)

                ScrollView(.vertical, showsIndicators: false) {
                    VStack(alignment: .leading, spacing: 14) {
                        NLCard(l10n.t("自定义指令", "CUSTOM CODE")) {
                            HStack(spacing: 8) {
                                TextField(l10n.t("输入代码，例如 PAINKILLER", "Enter a code, e.g. PAINKILLER"), text: $customCode)
                                    .font(.system(size: 11, weight: .bold, design: .monospaced))
                                    .foregroundColor(NL.paper)
                                    .textInputAutocapitalization(.characters)
                                    .autocorrectionDisabled()
                                    .padding(.horizontal, 8)
                                    .padding(.vertical, 6)
                                    .background(RoundedRectangle(cornerRadius: 4).fill(NL.ink3))
                                NLSmallButton(title: l10n.t("执行", "APPLY"), tint: NL.acid, filled: true) {
                                    let c = customCode.trimmingCharacters(in: .whitespaces).uppercased()
                                    guard !c.isEmpty else { return }
                                    apply(c)
                                }
                            }
                        }

                        ForEach(CHEAT_CATEGORIES, id: \.self) { cat in
                            NLCard(cheatCategoryTitle(cat, l10n.isZh)) {
                                VStack(alignment: .leading, spacing: 6) {
                                    ForEach(items.filter { $0.category == cat }) { item in
                                        HStack(spacing: 8) {
                                            VStack(alignment: .leading, spacing: 2) {
                                                HStack(spacing: 6) {
                                                    Text(item.name)
                                                        .font(.system(size: 12, weight: .bold))
                                                        .foregroundColor(NL.paper)
                                                    Text(item.code)
                                                        .font(.system(size: 9, weight: .bold, design: .monospaced))
                                                        .foregroundColor(NL.acid)
                                                }
                                                Text(item.desc)
                                                    .font(.system(size: 9, weight: .medium))
                                                    .foregroundColor(NL.muted)
                                            }
                                            Spacer(minLength: 0)
                                            NLSmallButton(title: l10n.t("启用", "ON"), tint: NL.amber) { apply(item.code) }
                                        }
                                        .padding(.vertical, 4)
                                    }
                                }
                            }
                        }
                    }
                    .padding(16)
                }
            }

            if let msg = toastMessage {
                VStack {
                    Spacer()
                    Text(msg)
                        .font(.system(size: 12, weight: .bold, design: .monospaced))
                        .foregroundColor(NL.ink)
                        .padding(.horizontal, 14)
                        .padding(.vertical, 8)
                        .background(Capsule().fill(NL.acid))
                        .padding(.bottom, 24)
                }
                .allowsHitTesting(false)
            }
        }
        .preferredColorScheme(.dark)
    }

    private func apply(_ code: String) {
        onApply(code)
        withAnimation { toastMessage = l10n.t("已发送指令：\(code)", "Sent cheat: \(code)") }
        DispatchQueue.main.asyncAfter(deadline: .now() + 1.0) { dismiss() }
    }
}

struct HUDButtonDef: Identifiable {
    let id: Int
    let name: String
    let label: String
    let anchorType: AnchorType
    let baseOffset: CGPoint
    let baseRadius: CGFloat
}

enum AnchorType {
    case topLeft
    case topRight
    case bottomRight
    case stick
}

let HUD_BUTTON_DEFS: [HUDButtonDef] = [
    HUDButtonDef(id: 0, name: "FIRE (射击 / 油门)", label: "FIRE", anchorType: .bottomRight, baseOffset: CGPoint(x: 62, y: 68), baseRadius: 44),
    HUDButtonDef(id: 1, name: "AIM (瞄准 / 刹车)", label: "AIM", anchorType: .bottomRight, baseOffset: CGPoint(x: 158, y: 46), baseRadius: 31),
    HUDButtonDef(id: 2, name: "JUMP (跳跃 / 手刹)", label: "JUMP", anchorType: .bottomRight, baseOffset: CGPoint(x: 58, y: 168), baseRadius: 28),
    HUDButtonDef(id: 3, name: "ENTER (上/下车)", label: "ENTER", anchorType: .bottomRight, baseOffset: CGPoint(x: 140, y: 132), baseRadius: 26),
    HUDButtonDef(id: 4, name: "RELOAD (换弹 / 喇叭)", label: "RELOAD", anchorType: .bottomRight, baseOffset: CGPoint(x: 222, y: 98), baseRadius: 24),
    HUDButtonDef(id: 5, name: "WEAPON (武器)", label: "WEAPON", anchorType: .topRight, baseOffset: CGPoint(x: 30, y: 30), baseRadius: 22),
    HUDButtonDef(id: 6, name: "COVER (掩体 / 电台)", label: "COVER", anchorType: .topRight, baseOffset: CGPoint(x: 84, y: 30), baseRadius: 22),
    HUDButtonDef(id: 7, name: "CROUCH (蹲下 / 后视)", label: "CROUCH", anchorType: .topRight, baseOffset: CGPoint(x: 138, y: 30), baseRadius: 22),
    HUDButtonDef(id: 8, name: "CAM (视角)", label: "CAM", anchorType: .topRight, baseOffset: CGPoint(x: 192, y: 30), baseRadius: 22),
    HUDButtonDef(id: 9, name: "MENU (NIGHTLINE 菜单)", label: "MENU", anchorType: .topRight, baseOffset: CGPoint(x: 246, y: 30), baseRadius: 22),
    HUDButtonDef(id: 10, name: "PAUSE (暂停)", label: "PAUSE", anchorType: .topLeft, baseOffset: CGPoint(x: 30, y: 30), baseRadius: 22),
    HUDButtonDef(id: 11, name: "PHONE (手机)", label: "PHONE", anchorType: .topLeft, baseOffset: CGPoint(x: 84, y: 30), baseRadius: 22),
    HUDButtonDef(id: 12, name: "MENU KEYS (方向键)", label: "MENU\nKEYS", anchorType: .topLeft, baseOffset: CGPoint(x: 138, y: 30), baseRadius: 22),
    HUDButtonDef(id: 13, name: "SWITCH (切换角色)", label: "SWITCH", anchorType: .topLeft, baseOffset: CGPoint(x: 192, y: 30), baseRadius: 22),
    HUDButtonDef(id: 14, name: "1ST POV (第一人称)", label: "1ST\nPOV", anchorType: .topLeft, baseOffset: CGPoint(x: 246, y: 30), baseRadius: 22),
    HUDButtonDef(id: 15, name: "FIRE 副键 (左侧开火)", label: "FIRE", anchorType: .topLeft, baseOffset: CGPoint(x: 45, y: 112), baseRadius: 29),
    HUDButtonDef(id: 16, name: "JOYSTICK (移动摇杆)", label: "", anchorType: .stick, baseOffset: CGPoint(x: 0, y: 0), baseRadius: 58)
]

struct HUDEditorView: View {
    @Environment(\.dismiss) private var dismiss
    @ObservedObject var settings: Settings
    @State private var selectedId: Int = 0
    @State private var offsets: [Int: CGSize] = [:]
    @State private var scales: [Int: Double] = [:]
    @State private var draggingId: Int? = nil
    @State private var dragTranslation: CGSize = .zero
    @State private var toastMessage: String?
    @State private var isCollapsed: Bool = false
    @State private var manualDockTop: Bool? = nil

    var body: some View {
        GeometryReader { geo in
            ZStack {
                Color.black.ignoresSafeArea()

                // Subtle grid background
                Path { path in
                    let step: CGFloat = 40
                    for x in stride(from: 0, through: geo.size.width, by: step) {
                        path.move(to: CGPoint(x: x, y: 0))
                        path.addLine(to: CGPoint(x: x, y: geo.size.height))
                    }
                    for y in stride(from: 0, through: geo.size.height, by: step) {
                        path.move(to: CGPoint(x: 0, y: y))
                        path.addLine(to: CGPoint(x: geo.size.width, y: y))
                    }
                }
                .stroke(Color.white.opacity(0.04), lineWidth: 1)
                .ignoresSafeArea()

                // Screen center crosshair
                Path { path in
                    let cx = geo.size.width / 2
                    let cy = geo.size.height / 2
                    path.move(to: CGPoint(x: cx - 20, y: cy))
                    path.addLine(to: CGPoint(x: cx + 20, y: cy))
                    path.move(to: CGPoint(x: cx, y: cy - 20))
                    path.addLine(to: CGPoint(x: cx, y: cy + 20))
                }
                .stroke(Color.white.opacity(0.15), lineWidth: 1)

                // Render Buttons Canvas
                ForEach(HUD_BUTTON_DEFS) { def in
                    renderButton(def, in: geo)
                }

                // Floating Dynamic Toolbar (never obscures selected button)
                VStack(spacing: 6) {
                    if isCollapsed {
                        if shouldDockTop(in: geo) {
                            collapsedBar(geo: geo, isTop: true)
                        } else {
                            collapsedBar(geo: geo, isTop: false)
                        }
                    } else {
                        let isTop = shouldDockTop(in: geo)
                        if isTop {
                            editorToolbar(geo: geo, isTop: true)
                            selectedButtonControls
                        } else {
                            selectedButtonControls
                            editorToolbar(geo: geo, isTop: false)
                        }
                    }
                }
                .padding(.horizontal, 16)
                .padding(.vertical, 8)
                // Disable only the transparent background; disabling this parent
                // also disables its toolbar buttons and sliders.
                .background(Color.clear.allowsHitTesting(false))
                .frame(maxWidth: .infinity, maxHeight: .infinity,
                       alignment: shouldDockTop(in: geo) ? .top : .bottom)
                .animation(.easeInOut(duration: 0.25), value: isCollapsed)
                .animation(.easeInOut(duration: 0.25), value: manualDockTop)
                .animation(.easeInOut(duration: 0.25), value: selectedId)

                // Toast notification
                if let msg = toastMessage {
                    VStack {
                        Spacer()
                        Text(msg)
                            .font(.callout.bold())
                            .foregroundColor(.white)
                            .padding(.horizontal, 16)
                            .padding(.vertical, 10)
                            .background(Color.black.opacity(0.85))
                            .clipShape(Capsule())
                            .overlay(Capsule().stroke(Color.blue, lineWidth: 1))
                            .shadow(radius: 6)
                            .padding(.bottom, 24)
                            .transition(.move(edge: .bottom).combined(with: .opacity))
                    }
                    .allowsHitTesting(false)
                }
            }
            .coordinateSpace(name: "hudCanvas")
        }
        .onAppear(perform: loadLayout)
    }

    private func shouldDockTop(in geo: GeometryProxy) -> Bool {
        if let manual = manualDockTop { return manual }
        return false
    }

    private func editorToolbar(geo: GeometryProxy, isTop: Bool) -> some View {
        HStack(spacing: 10) {
            Button("取消") {
                dismiss()
            }
            .buttonStyle(.bordered)
            .tint(.secondary)

            Button(action: {
                let current = shouldDockTop(in: geo)
                manualDockTop = !current
            }) {
                HStack(spacing: 4) {
                    Image(systemName: isTop ? "arrow.down.to.line" : "arrow.up.to.line")
                    Text(isTop ? "移到底部" : "移到顶部")
                }
                .font(.caption.bold())
            }
            .buttonStyle(.bordered)
            .tint(.cyan)

            Spacer()

            Text("HUD EDITOR")
                .font(.subheadline.bold())
                .foregroundColor(.white)

            Spacer()

            Button(action: {
                isCollapsed = true
            }) {
                HStack(spacing: 4) {
                    Image(systemName: "arrow.down.right.and.arrow.up.left")
                    Text("收起")
                }
                .font(.caption.bold())
            }
            .buttonStyle(.bordered)
            .tint(.orange)

            Button("全部重置") {
                for i in 0..<17 {
                    offsets[i] = .zero
                    scales[i] = 1.0
                }
                showToast("已将所有按钮恢复默认")
            }
            .buttonStyle(.bordered)
            .tint(.red)

            Button("保存并应用") {
                saveLayout()
                dismiss()
            }
            .buttonStyle(.borderedProminent)
            .tint(.green)
        }
        .padding(.horizontal, 12)
        .padding(.vertical, 8)
        .background(.ultraThinMaterial)
        .clipShape(RoundedRectangle(cornerRadius: 12))
        .allowsHitTesting(true)
    }

    private func collapsedBar(geo: GeometryProxy, isTop: Bool) -> some View {
        HStack(spacing: 12) {
            Button("取消") { dismiss() }
                .buttonStyle(.bordered)
                .tint(.secondary)

            Spacer()

            Button(action: { isCollapsed = false }) {
                HStack(spacing: 6) {
                    Image(systemName: "slider.horizontal.3")
                    Text("显示 HUD 面板")
                }
                .font(.caption.bold())
                .padding(.horizontal, 8)
                .padding(.vertical, 4)
            }
            .buttonStyle(.borderedProminent)
            .tint(.blue)

            Spacer()

            Button("保存并应用") {
                saveLayout()
                dismiss()
            }
            .buttonStyle(.borderedProminent)
            .tint(.green)
        }
        .padding(.horizontal, 12)
        .padding(.vertical, 6)
        .background(.ultraThinMaterial)
        .clipShape(Capsule())
        .shadow(radius: 6)
        .allowsHitTesting(true)
    }

    private var selectedButtonControls: some View {
        let currentDef = HUD_BUTTON_DEFS.first(where: { $0.id == selectedId }) ?? HUD_BUTTON_DEFS[0]
        let currentScale = scales[selectedId] ?? 1.0

        return HStack(spacing: 14) {
            // Button selector picker
            Menu {
                ForEach(HUD_BUTTON_DEFS) { def in
                    Button(def.name) {
                        selectedId = def.id
                    }
                }
            } label: {
                HStack(spacing: 4) {
                    Text(currentDef.name)
                        .font(.caption.bold())
                        .foregroundColor(.cyan)
                    Image(systemName: "chevron.up.chevron.down")
                        .font(.caption2)
                        .foregroundColor(.cyan)
                }
                .padding(.horizontal, 10)
                .padding(.vertical, 6)
                .background(Color.cyan.opacity(0.15))
                .clipShape(RoundedRectangle(cornerRadius: 8))
            }

            Divider().frame(height: 20)

            // Scale slider & buttons
            HStack(spacing: 6) {
                Text("缩放:")
                    .font(.caption)
                    .foregroundColor(.secondary)

                Button(action: { adjustScale(-0.05) }) {
                    Image(systemName: "minus.circle")
                        .font(.caption.bold())
                }

                Slider(value: Binding(
                    get: { scales[selectedId] ?? 1.0 },
                    set: { scales[selectedId] = (round($0 * 20) / 20) }
                ), in: 0.5...2.2, step: 0.05)
                .frame(width: 110)

                Button(action: { adjustScale(0.05) }) {
                    Image(systemName: "plus.circle")
                        .font(.caption.bold())
                }

                Text(String(format: "%.2f×", currentScale))
                    .font(.caption.monospacedDigit())
                    .frame(width: 42, alignment: .trailing)
            }

            Divider().frame(height: 20)

            // D-Pad nudge arrows
            HStack(spacing: 3) {
                Text("移动:")
                    .font(.caption)
                    .foregroundColor(.secondary)
                Button(action: { nudge(dx: -4, dy: 0) }) {
                    Image(systemName: "arrow.left.square.fill")
                }
                Button(action: { nudge(dx: 0, dy: -4) }) {
                    Image(systemName: "arrow.up.square.fill")
                }
                Button(action: { nudge(dx: 0, dy: 4) }) {
                    Image(systemName: "arrow.down.square.fill")
                }
                Button(action: { nudge(dx: 4, dy: 0) }) {
                    Image(systemName: "arrow.right.square.fill")
                }
            }
            .font(.body)

            Divider().frame(height: 20)

            Button("重置该按钮") {
                offsets[selectedId] = .zero
                scales[selectedId] = 1.0
                showToast("已重置 \(currentDef.name)")
            }
            .font(.caption)
            .buttonStyle(.bordered)
        }
        .padding(.horizontal, 12)
        .padding(.vertical, 6)
        .background(.ultraThinMaterial)
        .clipShape(RoundedRectangle(cornerRadius: 10))
        .allowsHitTesting(true)
    }

    private func renderButton(_ def: HUDButtonDef, in geo: GeometryProxy) -> some View {
        let isSelected = (selectedId == def.id)
        let pos = buttonCenter(for: def, in: geo)
        let bScale = CGFloat(settings.buttonScale)
        let cScale = CGFloat(scales[def.id] ?? 1.0)
        let radius = def.baseRadius * bScale * cScale
        let diameter = radius * 2.0

        return ZStack {
            if def.id == 16 {
                Circle()
                    .stroke(isSelected ? Color.yellow : Color.white.opacity(0.35), lineWidth: isSelected ? 3 : 1.5)
                    .background(Circle().fill(Color.white.opacity(0.12)))
                    .frame(width: diameter, height: diameter)
                Circle()
                    .fill(isSelected ? Color.yellow.opacity(0.7) : Color.white.opacity(0.35))
                    .frame(width: diameter * (26.0 / 58.0), height: diameter * (26.0 / 58.0))
            } else {
                Circle()
                    .stroke(isSelected ? Color.yellow : Color.white.opacity(0.4), lineWidth: isSelected ? 3 : 1.5)
                    .background(Circle().fill(isSelected ? Color.white.opacity(0.45) : Color.white.opacity(settings.buttonOpacity)))
                    .frame(width: diameter, height: diameter)
                    .shadow(color: isSelected ? Color.yellow.opacity(0.8) : Color.black.opacity(0.3), radius: isSelected ? 6 : 2)

                Text(def.label)
                    .font(.system(size: max(8, min(16, radius * 0.42)), weight: .bold))
                    .foregroundColor(Color.white.opacity(0.95))
                    .multilineTextAlignment(.center)
            }
        }
        // Keep the hit region the size of the button, before positioning it.
        .frame(width: diameter, height: diameter)
        .contentShape(Circle().scale(1.3))
        .gesture(
            DragGesture(minimumDistance: 0, coordinateSpace: .named("hudCanvas"))
                .onChanged { value in
                    if selectedId != def.id {
                        selectedId = def.id
                    }
                    draggingId = def.id
                    dragTranslation = value.translation
                }
                .onEnded { value in
                    let base = offsets[def.id] ?? .zero
                    offsets[def.id] = CGSize(
                        width: base.width + value.translation.width,
                        height: base.height + value.translation.height
                    )
                    dragTranslation = .zero
                    draggingId = nil
                }
        )
        .position(x: pos.x, y: pos.y)
    }

    private func buttonCenter(for def: HUDButtonDef, in geo: GeometryProxy) -> CGPoint {
        let sw = geo.size.width
        let sh = geo.size.height

        let bScale = CGFloat(settings.buttonScale)
        let bOx = CGFloat(settings.buttonOffsetX)
        let bOy = CGFloat(settings.buttonOffsetY)

        let saved = offsets[def.id] ?? .zero
        let currentDrag = (draggingId == def.id) ? dragTranslation : .zero
        let cDx = saved.width + currentDrag.width
        let cDy = saved.height + currentDrag.height
        let cScale = CGFloat(scales[def.id] ?? 1.0)

        var x: CGFloat = 0
        var y: CGFloat = 0

        switch def.anchorType {
        case .bottomRight:
            x = sw - def.baseOffset.x * bScale - bOx + cDx
            y = sh - def.baseOffset.y * bScale - bOy + cDy
        case .topRight:
            x = sw - def.baseOffset.x * bScale + cDx
            y = def.baseOffset.y * bScale + cDy
        case .topLeft:
            x = def.baseOffset.x * bScale + cDx
            y = def.baseOffset.y * bScale + cDy
        case .stick:
            let sOx = CGFloat(settings.stickOffsetX)
            let sOy = CGFloat(settings.stickOffsetY)
            let stickRadius = 58.0 * bScale * cScale
            x = 40.0 + stickRadius + sOx + cDx
            y = sh - 30.0 - stickRadius - sOy + cDy
        }

        return CGPoint(x: x, y: y)
    }

    private func loadLayout() {
        for i in 0..<17 {
            if let arr = settings.customButtons[i], arr.count >= 3 {
                offsets[i] = CGSize(width: arr[0], height: arr[1])
                scales[i] = arr[2]
            } else {
                offsets[i] = .zero
                scales[i] = 1.0
            }
        }
    }

    private func saveLayout() {
        for i in 0..<17 {
            let off = offsets[i] ?? .zero
            let sc = scales[i] ?? 1.0
            if abs(off.width) < 0.5 && abs(off.height) < 0.5 && abs(sc - 1.0) < 0.01 {
                settings.customButtons.removeValue(forKey: i)
            } else {
                settings.customButtons[i] = [Double(off.width), Double(off.height), sc]
            }
        }
        do { try settings.save() } catch {}
        settings.applyCustomLayout()
    }

    private func adjustScale(_ delta: Double) {
        let current = scales[selectedId] ?? 1.0
        let next = max(0.5, min(2.2, (round((current + delta) * 20) / 20)))
        scales[selectedId] = next
    }

    private func nudge(dx: CGFloat, dy: CGFloat) {
        let current = offsets[selectedId] ?? .zero
        offsets[selectedId] = CGSize(width: current.width + dx, height: current.height + dy)
    }

    private func showToast(_ msg: String) {
        withAnimation { toastMessage = msg }
        DispatchQueue.main.asyncAfter(deadline: .now() + 1.2) {
            withAnimation { toastMessage = nil }
        }
    }
}

// MARK: - NIGHTLINE 通用组件 / Shared components

struct SegOption<Value: Equatable>: Identifiable {
    let label: String
    let value: Value
    var id: String { label }
}

struct NLSeg<Value: Equatable>: View {
    let options: [SegOption<Value>]
    @Binding var value: Value
    var tint: Color = NL.acid

    var body: some View {
        HStack(spacing: 2) {
            ForEach(options) { opt in
                Button(action: { value = opt.value }) {
                    Text(opt.label)
                        .font(.system(size: 10, weight: .bold, design: .monospaced))
                        .foregroundColor(value == opt.value ? NL.ink : NL.muted)
                        .lineLimit(1)
                        .minimumScaleFactor(0.75)
                        .padding(.horizontal, 6)
                        .padding(.vertical, 5)
                        .frame(maxWidth: .infinity)
                        .background(
                            RoundedRectangle(cornerRadius: 3)
                                .fill(value == opt.value ? tint : Color.clear)
                        )
                }
                .buttonStyle(.plain)
            }
        }
        .padding(2)
        .background(RoundedRectangle(cornerRadius: 5).fill(NL.ink3))
        .overlay(RoundedRectangle(cornerRadius: 5).stroke(NL.line, lineWidth: 1))
    }
}

struct NLCard<Content: View>: View {
    let title: String?
    let content: Content

    init(_ title: String? = nil, @ViewBuilder content: () -> Content) {
        self.title = title
        self.content = content()
    }

    var body: some View {
        VStack(alignment: .leading, spacing: 8) {
            if let title = title {
                Text(title)
                    .font(.system(size: 9, weight: .bold, design: .monospaced))
                    .foregroundColor(NL.muted)
                    .kerning(1.2)
            }
            content
        }
        .padding(11)
        .frame(maxWidth: .infinity, alignment: .leading)
        .background(RoundedRectangle(cornerRadius: 8).fill(NL.ink2.opacity(0.9)))
        .overlay(RoundedRectangle(cornerRadius: 8).stroke(NL.line, lineWidth: 1))
    }
}

struct NLSmallButton: View {
    let title: String
    var icon: String? = nil
    var tint: Color = NL.acid
    var filled: Bool = false
    let action: () -> Void

    var body: some View {
        Button(action: action) {
            HStack(spacing: 5) {
                if let icon = icon {
                    Image(systemName: icon).font(.system(size: 10, weight: .bold))
                }
                if !title.isEmpty {
                    Text(title).font(.system(size: 10, weight: .bold, design: .monospaced)).lineLimit(1)
                }
            }
            .foregroundColor(filled ? NL.ink : tint)
            .padding(.horizontal, 10)
            .padding(.vertical, 6)
            .background(RoundedRectangle(cornerRadius: 4).fill(filled ? tint : tint.opacity(0.13)))
            .overlay(RoundedRectangle(cornerRadius: 4).stroke(tint.opacity(filled ? 0 : 0.45), lineWidth: 1))
        }
        .buttonStyle(.plain)
    }
}

struct NLSettingRow<Content: View>: View {
    let title: String
    let content: Content

    init(_ title: String, @ViewBuilder content: () -> Content) {
        self.title = title
        self.content = content()
    }

    var body: some View {
        HStack(spacing: 10) {
            Text(title)
                .font(.system(size: 9.5, weight: .bold, design: .monospaced))
                .foregroundColor(NL.muted)
                .frame(width: 124, alignment: .leading)
                .lineLimit(2)
                .minimumScaleFactor(0.8)
            content
        }
    }
}

struct NLToggleRow: View {
    let title: String
    let detail: String?
    @Binding var isOn: Bool
    var tint: Color = NL.acid

    var body: some View {
        HStack(spacing: 10) {
            VStack(alignment: .leading, spacing: 1) {
                Text(title)
                    .font(.system(size: 11, weight: .bold))
                    .foregroundColor(NL.paper)
                if let detail = detail {
                    Text(detail)
                        .font(.system(size: 8.5, weight: .medium, design: .monospaced))
                        .foregroundColor(NL.muted2)
                }
            }
            Spacer(minLength: 0)
            Toggle("", isOn: $isOn).labelsHidden().tint(tint)
        }
    }
}

// 程序化主视觉：夜色天际线 + 强调色落日
let nlSkylineHeights: [CGFloat] = [0.22, 0.38, 0.30, 0.54, 0.44, 0.70, 0.36, 0.60, 0.28, 0.46, 0.74, 0.42, 0.34, 0.52]

struct NLHeroScene: View {
    var accent: Color

    var body: some View {
        GeometryReader { geo in
            let w = geo.size.width
            let h = geo.size.height
            ZStack {
                LinearGradient(colors: [NL.ink3, NL.ink], startPoint: .top, endPoint: .bottom)
                Circle()
                    .fill(RadialGradient(colors: [accent.opacity(0.32), accent.opacity(0.0)], center: .center, startRadius: 2, endRadius: w * 0.5))
                    .frame(width: w, height: w)
                    .offset(x: w * 0.26, y: -h * 0.5)
                Circle()
                    .fill(LinearGradient(colors: [accent.opacity(0.92), accent.opacity(0.04)], startPoint: .top, endPoint: .bottom))
                    .frame(width: h * 0.56, height: h * 0.56)
                    .offset(x: w * 0.24, y: -h * 0.12)
                HStack(alignment: .bottom, spacing: 5) {
                    ForEach(0..<nlSkylineHeights.count, id: \.self) { i in
                        RoundedRectangle(cornerRadius: 1)
                            .fill(NL.ink)
                            .frame(width: 13, height: h * nlSkylineHeights[i])
                    }
                }
                .frame(maxWidth: .infinity, maxHeight: .infinity, alignment: .bottomTrailing)
                .padding(.trailing, 14)
                Path { path in
                    var y: CGFloat = 0
                    while y < h {
                        path.move(to: CGPoint(x: 0, y: y))
                        path.addLine(to: CGPoint(x: w, y: y))
                        y += 16
                    }
                }
                .stroke(Color.white.opacity(0.035), lineWidth: 1)
            }
            .clipped()
        }
    }
}

struct LauncherView: View {
    @StateObject private var s = Settings()
    @ObservedObject private var importer = Importer.shared
    @ObservedObject private var l10n = L10n.shared
    @State private var tab = 0
    @State private var error: String?
    @State private var picking = false
    @State private var showingCheatSheet = false
    @State private var showingHUDEditor = false
    @State private var showingAlert = false
    @State private var alertTitle = ""
    @State private var alertMessage = ""
    @State private var launching = false
    @State private var launchStep = 0
    var isOverlay: Bool = false
    let play: () -> Void

    // MARK: 根视图

    var body: some View {
        GeometryReader { geo in
            ZStack {
                background
                VStack(spacing: 0) {
                    topBar
                    HStack(spacing: 0) {
                        rail
                        content
                    }
                    console
                }
                if launching {
                    launchOverlay
                }
            }
            .frame(width: geo.size.width, height: geo.size.height)
        }
        .background(NL.ink.ignoresSafeArea())
        .preferredColorScheme(.dark)
        .fileImporter(isPresented: $picking, allowedContentTypes: [.zip]) { result in
            if case .success(let url) = result { importer.run(url) }
        }
        .sheet(isPresented: $showingCheatSheet) {
            CheatMenuView(onApply: { code in
                code.withCString { muguet_apply_cheat($0) }
            })
        }
        .fullScreenCover(isPresented: $showingHUDEditor) {
            HUDEditorView(settings: s)
        }
        .alert(alertTitle, isPresented: $showingAlert) {
            Button("OK", role: .cancel) { }
        } message: {
            Text(alertMessage)
        }
    }

    private var background: some View {
        ZStack {
            NL.ink
            RadialGradient(colors: [NL.ice.opacity(0.06), Color.clear], center: .topTrailing, startRadius: 10, endRadius: 520)
            RadialGradient(colors: [NL.acid.opacity(0.05), Color.clear], center: .bottomLeading, startRadius: 10, endRadius: 460)
        }
        .ignoresSafeArea()
    }

    // MARK: 顶栏

    private var topBar: some View {
        HStack(spacing: 12) {
            HStack(spacing: 8) {
                ZStack {
                    RoundedRectangle(cornerRadius: 4)
                        .stroke(NL.acid, lineWidth: 1.5)
                        .frame(width: 22, height: 22)
                    Text("N")
                        .font(.system(size: 13, weight: .black))
                        .foregroundColor(NL.acid)
                }
                Text("NIGHTLINE")
                    .font(.system(size: 16, weight: .heavy))
                    .foregroundColor(NL.paper)
                    .kerning(1.2)
                Text(l10n.t("GTA V · iOS 启动器", "GTA V · iOS LAUNCHER"))
                    .font(.system(size: 8.5, weight: .medium, design: .monospaced))
                    .foregroundColor(NL.muted)
                    .kerning(0.8)
                    .lineLimit(1)
            }
            Spacer(minLength: 6)
            HStack(spacing: 6) {
                Circle()
                    .fill(importer.ready ? NL.acid : NL.danger)
                    .frame(width: 6, height: 6)
                Text(importer.ready ? l10n.t("游戏数据就绪", "GAME DATA READY") : l10n.t("缺少游戏数据", "NO GAME DATA"))
                    .font(.system(size: 8.5, weight: .bold, design: .monospaced))
                    .foregroundColor(NL.muted)
                    .lineLimit(1)
            }
            if isOverlay {
                NLSmallButton(title: l10n.t("退出应用", "EXIT APP"), icon: "power", tint: NL.danger) { exit(0) }
            }
            Button(action: { l10n.toggle() }) {
                Text(l10n.isZh ? "EN" : "中文")
                    .font(.system(size: 9, weight: .bold, design: .monospaced))
                    .foregroundColor(NL.acid)
                    .padding(.horizontal, 8)
                    .padding(.vertical, 4)
                    .overlay(RoundedRectangle(cornerRadius: 3).stroke(NL.line2, lineWidth: 1))
            }
            .buttonStyle(.plain)
        }
        .padding(.horizontal, 14)
        .frame(height: 40)
        .background(NL.ink.opacity(0.65))
        .overlay(Rectangle().fill(NL.line).frame(height: 1), alignment: .bottom)
    }

    // MARK: 左侧编号导航

    private var rail: some View {
        let items: [(String, String, String)] = [
            ("01", l10n.t("游戏", "GAME"), "play.fill"),
            ("02", l10n.t("联机", "ONLINE"), "network"),
            ("03", l10n.t("画质", "GRAPHICS"), "slider.horizontal.3"),
            ("04", l10n.t("数据", "DATA"), "cylinder.split.1x2")
        ]
        return VStack(alignment: .leading, spacing: 4) {
            ForEach(0..<items.count, id: \.self) { i in
                Button(action: { tab = i }) {
                    HStack(spacing: 7) {
                        Text(items[i].0)
                            .font(.system(size: 9, weight: .bold, design: .monospaced))
                            .foregroundColor(tab == i ? NL.acid : NL.muted2)
                        Image(systemName: items[i].2)
                            .font(.system(size: 10, weight: .bold))
                            .foregroundColor(tab == i ? NL.acid : NL.muted)
                            .frame(width: 14)
                        Text(items[i].1)
                            .font(.system(size: 13, weight: .bold))
                            .foregroundColor(tab == i ? NL.paper : NL.muted)
                            .lineLimit(1)
                        Spacer(minLength: 0)
                    }
                    .padding(.horizontal, 9)
                    .frame(height: 42)
                    .background(
                        ZStack(alignment: .leading) {
                            if tab == i {
                                LinearGradient(colors: [NL.acidDim, Color.clear], startPoint: .leading, endPoint: .trailing)
                                Rectangle().fill(NL.acid).frame(width: 2)
                            }
                        }
                    )
                    .contentShape(Rectangle())
                }
                .buttonStyle(.plain)
            }
            Spacer(minLength: 0)
            VStack(alignment: .leading, spacing: 3) {
                Text("v\(nlAppVersion)")
                    .font(.system(size: 8, weight: .bold, design: .monospaced))
                    .foregroundColor(NL.muted2)
                Text("ENGINE\nMUGUET")
                    .font(.system(size: 7, weight: .medium, design: .monospaced))
                    .foregroundColor(NL.muted2)
                    .lineSpacing(1)
            }
            .padding(.horizontal, 10)
            .padding(.bottom, 6)
        }
        .frame(width: 90)
        .frame(maxHeight: .infinity, alignment: .top)
        .background(NL.ink.opacity(0.35))
        .overlay(Rectangle().fill(NL.line).frame(width: 1), alignment: .trailing)
    }

    // MARK: 内容区

    @ViewBuilder private var content: some View {
        switch tab {
        case 0: gameTab
        case 1: onlineTab
        case 2: graphicsTab
        default: dataTab
        }
    }

    // MARK: 01 游戏

    private var gameTab: some View {
        ScrollView(.vertical, showsIndicators: false) {
            VStack(alignment: .leading, spacing: 10) {
                if !muguet_has_game_code() {
                    NLCard {
                        Text(l10n.t("此构建未内嵌游戏代码，无法启动游戏。", "This build has no embedded game code and cannot launch the game."))
                            .font(.system(size: 11, weight: .bold))
                            .foregroundColor(NL.danger)
                    }
                }
                hero
                modeCards
                if !importer.ready || importer.progress != nil {
                    importPanel
                }
                HStack(spacing: 8) {
                    NLSmallButton(title: l10n.t("导入 / 更换游戏数据", "IMPORT / REPLACE DATA"), icon: "folder.badge.plus", tint: NL.ice) {
                        picking = true
                    }
                    if !s.multiplayer {
                        NLSmallButton(title: l10n.t("作弊码", "CHEATS"), icon: "wand.and.stars", tint: NL.amber) {
                            showingCheatSheet = true
                        }
                    }
                    Spacer(minLength: 0)
                }
            }
            .padding(.horizontal, 14)
            .padding(.vertical, 10)
        }
    }

    private var hero: some View {
        let accent: Color = s.multiplayer ? NL.ice : (s.mode == 1 ? NL.amber : NL.acid)
        let kicker: String = s.multiplayer ? l10n.t("线上会话", "ONLINE SESSION") : (s.mode == 1 ? l10n.t("故事模式", "STORY MODE") : l10n.t("沙盒模式", "SANDBOX MODE"))
        let title: String = s.multiplayer ? "GTA ONLINE" : (s.mode == 1 ? "STORY MODE" : "SANDBOX")
        let desc: String
        if s.multiplayer {
            desc = l10n.t("与其他玩家在洛圣都同局游玩：创建房间、输入房间码加入，或进入公共大厅。",
                          "Play Los Santos with other players: host a room, join with a code, or enter the public lobby.")
        } else if s.mode == 1 {
            desc = l10n.t("从北扬克顿到洛圣都，完整体验三位主角的犯罪故事。",
                          "From North Yankton to Los Santos — the full three-protagonist story campaign.")
        } else {
            desc = l10n.t("开放世界自由探索，无剧情限制，支持作弊码与自定义画质。",
                          "Open-world free roam with no story limits, cheats and custom graphics.")
        }
        return ZStack(alignment: .bottomLeading) {
            NLHeroScene(accent: accent)
            LinearGradient(colors: [Color.clear, NL.ink.opacity(0.94)], startPoint: .top, endPoint: .bottom)
            VStack(alignment: .leading, spacing: 4) {
                HStack(spacing: 6) {
                    Rectangle().fill(accent).frame(width: 18, height: 1)
                    Text(kicker)
                        .font(.system(size: 8.5, weight: .bold, design: .monospaced))
                        .foregroundColor(accent)
                        .kerning(1.4)
                }
                Text(title)
                    .font(.system(size: 28, weight: .heavy))
                    .foregroundColor(NL.paper)
                    .kerning(0.6)
                Text(desc)
                    .font(.system(size: 10.5, weight: .medium))
                    .foregroundColor(NL.muted)
                    .lineSpacing(1.5)
                    .lineLimit(2)
            }
            .padding(13)
        }
        .frame(height: 126)
        .clipShape(RoundedRectangle(cornerRadius: 10))
        .overlay(RoundedRectangle(cornerRadius: 10).stroke(NL.line, lineWidth: 1))
    }

    private var modeCards: some View {
        HStack(spacing: 9) {
            modeCard(mode: 1, title: l10n.t("故事模式", "STORY MODE"), sub: l10n.t("完整剧情 · 三位主角", "Campaign · 3 protagonists"), icon: "book.fill", tint: NL.amber)
            modeCard(mode: 2, title: l10n.t("沙盒模式", "SANDBOX MODE"), sub: l10n.t("自由探索 · 作弊码全开", "Free roam · all cheats"), icon: "map.fill", tint: NL.acid)
        }
    }

    private func modeCard(mode: Int, title: String, sub: String, icon: String, tint: Color) -> some View {
        let active = s.mode == mode && !s.multiplayer
        return Button(action: {
            s.mode = mode
            s.multiplayer = false
            do { try s.save() } catch {}
            muguet_reload_settings()
        }) {
            HStack(spacing: 9) {
                Image(systemName: icon)
                    .font(.system(size: 14, weight: .bold))
                    .foregroundColor(active ? NL.ink : tint)
                    .frame(width: 30, height: 30)
                    .background(RoundedRectangle(cornerRadius: 6).fill(active ? tint : tint.opacity(0.14)))
                VStack(alignment: .leading, spacing: 2) {
                    Text(title)
                        .font(.system(size: 12.5, weight: .bold))
                        .foregroundColor(NL.paper)
                        .lineLimit(1)
                    Text(sub)
                        .font(.system(size: 8.5, weight: .medium, design: .monospaced))
                        .foregroundColor(NL.muted)
                        .lineLimit(1)
                        .minimumScaleFactor(0.8)
                }
                Spacer(minLength: 0)
                if active {
                    Image(systemName: "checkmark.circle.fill")
                        .font(.system(size: 12, weight: .bold))
                        .foregroundColor(tint)
                }
            }
            .padding(9)
            .frame(maxWidth: .infinity, alignment: .leading)
            .background(RoundedRectangle(cornerRadius: 8).fill(active ? NL.ink3 : NL.ink2.opacity(0.8)))
            .overlay(RoundedRectangle(cornerRadius: 8).stroke(active ? tint.opacity(0.8) : NL.line, lineWidth: 1))
        }
        .buttonStyle(.plain)
    }

    private var importPanel: some View {
        NLCard(l10n.t("游戏数据 / GAME DATA", "GAME DATA")) {
            if let p = importer.progress {
                VStack(alignment: .leading, spacing: 6) {
                    ProgressView(value: p).tint(NL.acid)
                    Text(l10n.t("正在导入… \(Int(p * 100))%", "Importing… \(Int(p * 100))%"))
                        .font(.system(size: 10, weight: .bold, design: .monospaced))
                        .foregroundColor(NL.acid)
                }
            } else {
                VStack(alignment: .leading, spacing: 5) {
                    Text(l10n.t("未检测到游戏数据。点击下方「导入 / 更换游戏数据」选择兼容的 game.zip；也可以把解压后的 data 与 b 文件夹放到 文件 App → 我的 iPhone → NIGHTLINE → game。",
                                 "No game data found. Import a compatible game.zip, or copy the extracted data and b folders into Files → On My iPhone → NIGHTLINE → game."))
                        .font(.system(size: 10, weight: .medium))
                        .foregroundColor(NL.muted)
                        .lineSpacing(2)
                    if let e = importer.error {
                        Text(e)
                            .font(.system(size: 10, weight: .bold))
                            .foregroundColor(NL.danger)
                    }
                }
            }
        }
    }

    // MARK: 02 联机

    private var onlineTab: some View {
        ScrollView(.vertical, showsIndicators: false) {
            VStack(alignment: .leading, spacing: 10) {
                NLCard(l10n.t("联机开关 / MULTIPLAYER", "MULTIPLAYER")) {
                    NLToggleRow(title: l10n.t("启用联机模式", "Enable multiplayer"),
                                detail: l10n.t("局域网或公共服务器同房间游玩", "Host or join a room over LAN / server"),
                                isOn: Binding(get: { s.multiplayer }, set: { v in
                                    s.multiplayer = v
                                    do { try s.save() } catch {}
                                    muguet_reload_settings()
                                }), tint: NL.ice)
                }
                if s.multiplayer {
                    NLCard(l10n.t("房间模式 / ROOM MODE", "ROOM MODE")) {
                        NLSeg(options: [
                            SegOption(label: l10n.t("创建", "CREATE"), value: "create"),
                            SegOption(label: l10n.t("加入", "JOIN"), value: "join"),
                            SegOption(label: l10n.t("公共", "PUBLIC"), value: "public"),
                            SegOption(label: "LAN", value: "lan")
                        ], value: $s.roomMode, tint: NL.ice)
                        if s.roomMode == "create" {
                            createRoomPanel
                        } else if s.roomMode == "join" {
                            joinRoomPanel
                        } else if s.roomMode == "public" {
                            publicPanel
                        } else {
                            lanPanel
                        }
                    }
                    NLCard(l10n.t("玩家 / PLAYER", "PLAYER")) {
                        nlField(l10n.t("玩家名称", "Player name"), text: $s.name, caps: .words)
                    }
                    NLCard(l10n.t("服务器 / SERVER", "SERVER")) {
                        nlField("18.143.103.253", text: $s.server, keyboard: .numbersAndPunctuation)
                        Text(l10n.t("公共服务器地址（LAN 模式下无需填写）。", "Public server address (not needed in LAN mode)."))
                            .font(.system(size: 8.5, weight: .medium))
                            .foregroundColor(NL.muted2)
                    }
                } else {
                    Text(l10n.t("开启联机模式后，可配置创建房间、房间码加入、公共大厅与局域网开房。",
                                 "Turn on multiplayer to host a room, join by code, use the public lobby, or host on LAN."))
                        .font(.system(size: 10, weight: .medium))
                        .foregroundColor(NL.muted2)
                        .padding(.horizontal, 4)
                }
            }
            .padding(.horizontal, 14)
            .padding(.vertical, 10)
        }
    }

    @ViewBuilder private var createRoomPanel: some View {
        HStack(spacing: 8) {
            VStack(alignment: .leading, spacing: 1) {
                Text(l10n.t("房间码", "ROOM CODE"))
                    .font(.system(size: 8, weight: .bold, design: .monospaced))
                    .foregroundColor(NL.muted2)
                    .kerning(1.0)
                Text(s.formattedCreateCode)
                    .font(.system(size: 20, weight: .heavy, design: .monospaced))
                    .foregroundColor(NL.acid)
            }
            Spacer(minLength: 0)
            NLSmallButton(title: "", icon: "arrow.clockwise", tint: NL.ice) {
                s.roomDigits = String(Int.random(in: 1000...9999))
            }
            NLSmallButton(title: l10n.t("复制", "COPY"), icon: "doc.on.doc", tint: NL.acid, filled: true) {
                UIPasteboard.general.string = s.formattedCreateCode
            }
        }
        NLSettingRow(l10n.t("游戏模式", "MODE")) {
            NLSeg(options: [
                SegOption(label: l10n.t("故事", "STORY"), value: 1),
                SegOption(label: l10n.t("沙盒", "SANDBOX"), value: 2)
            ], value: $s.mode)
        }
        NLSettingRow(l10n.t("规则", "RULES")) {
            NLSeg(options: [
                SegOption(label: l10n.t("和平合作", "CO-OP"), value: false),
                SegOption(label: "PvP", value: true)
            ], value: $s.pvp, tint: NL.amber)
        }
        NLSettingRow(l10n.t("人数上限", "CAPACITY")) {
            NLSeg(options: [
                SegOption(label: "32", value: 32),
                SegOption(label: "64", value: 64)
            ], value: $s.maxPlayers)
        }
        nlField(l10n.t("房间密码（可选）", "Room password (optional)"), text: $s.roomPass)
    }

    @ViewBuilder private var joinRoomPanel: some View {
        nlField(l10n.t("房间码（例如 SP-8621 / BX-5520）", "Room code (e.g. SP-8621 / BX-5520)"), text: $s.joinCode, caps: .characters)
        nlField(l10n.t("房间密码（若房主设置了）", "Room password (if any)"), text: $s.roomPass)
        Text(l10n.t("房间码前缀 S / B 决定故事或沙盒，X / P 决定 PvP 或和平；进入后以房主规则为准。",
                     "Prefix S/B picks Story or Sandbox, X/P picks PvP or Co-op; the host's rules apply."))
            .font(.system(size: 8.5, weight: .medium))
            .foregroundColor(NL.muted2)
    }

    @ViewBuilder private var publicPanel: some View {
        NLSeg(options: [
            SegOption(label: l10n.t("故事公共", "STORY PUBLIC"), value: 1),
            SegOption(label: l10n.t("沙盒公共", "SANDBOX PUBLIC"), value: 2)
        ], value: $s.mode)
        Text(l10n.t("加入公共大厅（支持 32 / 64 人同房），默认和平模式。",
                     "Join the public lobby (32 / 64 players), peaceful by default."))
            .font(.system(size: 9, weight: .medium))
            .foregroundColor(NL.muted)
    }

    @ViewBuilder private var lanPanel: some View {
        NLSeg(options: [
            SegOption(label: l10n.t("故事", "STORY"), value: 1),
            SegOption(label: l10n.t("沙盒", "SANDBOX"), value: 2)
        ], value: $s.mode)
        Text(l10n.t("在本地 Wi-Fi 开房（最多 \(s.maxPlayers) 人），本机 IP：\(localIPs().joined(separator: " / "))",
                     "Host on local Wi-Fi (up to \(s.maxPlayers) players). Local IP: \(localIPs().joined(separator: " / "))"))
            .font(.system(size: 10, weight: .bold, design: .monospaced))
            .foregroundColor(NL.ice)
            .textSelection(.enabled)
    }

    private func nlField(_ placeholder: String, text: Binding<String>, keyboard: UIKeyboardType = .default, caps: TextInputAutocapitalization = .never) -> some View {
        TextField(placeholder, text: text)
            .font(.system(size: 11, weight: .medium, design: .monospaced))
            .foregroundColor(NL.paper)
            .keyboardType(keyboard)
            .textInputAutocapitalization(caps)
            .autocorrectionDisabled()
            .padding(.horizontal, 8)
            .padding(.vertical, 6)
            .background(RoundedRectangle(cornerRadius: 4).fill(NL.ink3))
            .overlay(RoundedRectangle(cornerRadius: 4).stroke(NL.line, lineWidth: 1))
    }

    // MARK: 03 画质

    private var graphicsTab: some View {
        ScrollView(.vertical, showsIndicators: false) {
            VStack(alignment: .leading, spacing: 10) {
                NLCard(l10n.t("一键预设 / PRESETS", "PRESETS")) {
                    HStack(spacing: 8) {
                        NLSmallButton(title: "120 FPS", icon: "bolt.fill", tint: NL.acid, filled: true) {
                            s.apply120FpsBoost()
                            showAlert(l10n.t("已启用 120 FPS 预设", "120 FPS preset applied"),
                                      l10n.t("已写入 50% 分辨率、低纹理、ProMotion 同步与深度优化，并保存配置。",
                                              "50% scale, low textures, ProMotion sync and deep optimization saved."))
                        }
                        NLSmallButton(title: l10n.t("均衡", "BALANCED"), icon: "dial.medium", tint: NL.ice) {
                            s.applyBalancedPreset()
                            showAlert(l10n.t("已启用均衡预设", "Balanced preset applied"),
                                      l10n.t("60 FPS · 50% 分辨率 · 中纹理 · 标准视距。", "60 FPS · 50% scale · medium textures."))
                        }
                        NLSmallButton(title: l10n.t("低内存", "LOW RAM"), icon: "leaf.fill", tint: NL.amber) {
                            s.applyLowRamMode()
                            showAlert(l10n.t("已启用低内存预设", "Low RAM preset applied"),
                                      l10n.t("35% 分辨率、30 FPS、关闭抗锯齿并写入低内存配置。",
                                              "35% scale, 30 FPS, FXAA off and low-memory profile."))
                        }
                        Spacer(minLength: 0)
                        NLSmallButton(title: l10n.t("修复黑屏", "FIX BLACK SCREEN"), icon: "arrow.counterclockwise.circle.fill", tint: NL.danger) {
                            resetGraphicsToSafe()
                        }
                    }
                }

                NLCard(l10n.t("显示 / DISPLAY", "DISPLAY")) {
                    NLSettingRow(l10n.t("帧率上限", "FRAME LIMIT")) {
                        NLSeg(options: [
                            SegOption(label: "30", value: 30),
                            SegOption(label: "60", value: 60),
                            SegOption(label: "120", value: 120)
                        ], value: $s.fps)
                    }
                    NLSettingRow(l10n.t("分辨率缩放", "RESOLUTION")) {
                        NLSeg(options: [
                            SegOption(label: "35%", value: 0.35),
                            SegOption(label: "50%", value: 0.5),
                            SegOption(label: "65%", value: 0.65),
                            SegOption(label: "75%", value: 0.75),
                            SegOption(label: "100%", value: 1.0)
                        ], value: $s.scale)
                    }
                    NLSettingRow(l10n.t("纹理质量", "TEXTURES")) {
                        NLSeg(options: [
                            SegOption(label: l10n.t("低", "LOW"), value: 0),
                            SegOption(label: l10n.t("中", "MID"), value: 1),
                            SegOption(label: l10n.t("高", "HIGH"), value: 2)
                        ], value: $s.textures)
                    }
                    NLToggleRow(title: l10n.t("ProMotion 120Hz 同步", "ProMotion 120Hz sync"),
                                detail: l10n.t("CADisplayLink 锁帧，减少掉帧", "CADisplayLink pacing to cut stutter"),
                                isOn: $s.promotionSync)
                    NLToggleRow(title: l10n.t("深度优化", "Deep optimisation"),
                                detail: l10n.t("限制阴影/草丛/抗锯齿以稳住帧率", "Clamp shadows, grass and AA for stable FPS"),
                                isOn: $s.deepOptimization)
                }

                NLCard(l10n.t("游戏内图形 / IN-GAME GRAPHICS", "IN-GAME GRAPHICS")) {
                    NLSettingRow(l10n.t("阴影质量", "SHADOWS")) {
                        NLSeg(options: [
                            SegOption(label: l10n.t("普通", "NORMAL"), value: 1),
                            SegOption(label: l10n.t("高", "HIGH"), value: 2),
                            SegOption(label: l10n.t("极高", "VERY HIGH"), value: 3)
                        ], value: $s.shadowQuality)
                    }
                    NLSettingRow(l10n.t("阴影距离", "SHADOW DIST")) {
                        NLSeg(options: [
                            SegOption(label: l10n.t("近", "NEAR"), value: 0.5),
                            SegOption(label: l10n.t("标准", "NORMAL"), value: 1.0),
                            SegOption(label: l10n.t("远", "FAR"), value: 1.5)
                        ], value: $s.shadowDistance)
                    }
                    NLSettingRow(l10n.t("反射质量", "REFLECTIONS")) {
                        NLSeg(options: [
                            SegOption(label: l10n.t("普通", "NORMAL"), value: 1),
                            SegOption(label: l10n.t("高", "HIGH"), value: 2),
                            SegOption(label: l10n.t("极高", "VERY HIGH"), value: 3)
                        ], value: $s.reflectionQuality)
                    }
                    NLSettingRow(l10n.t("草地质量", "GRASS")) {
                        NLSeg(options: [
                            SegOption(label: l10n.t("普通", "NORMAL"), value: 0),
                            SegOption(label: l10n.t("高", "HIGH"), value: 1),
                            SegOption(label: l10n.t("极高", "VERY HIGH"), value: 2)
                        ], value: $s.grassQuality)
                    }
                    NLSettingRow(l10n.t("水面质量", "WATER")) {
                        NLSeg(options: [
                            SegOption(label: l10n.t("普通", "NORMAL"), value: 0),
                            SegOption(label: l10n.t("高", "HIGH"), value: 1),
                            SegOption(label: l10n.t("极高", "VERY HIGH"), value: 2)
                        ], value: $s.waterQuality)
                    }
                    NLSettingRow(l10n.t("粒子效果", "PARTICLES")) {
                        NLSeg(options: [
                            SegOption(label: l10n.t("普通", "NORMAL"), value: 0),
                            SegOption(label: l10n.t("高", "HIGH"), value: 1),
                            SegOption(label: l10n.t("极高", "VERY HIGH"), value: 2)
                        ], value: $s.particleQuality)
                    }
                    NLSettingRow(l10n.t("后期特效", "POST FX")) {
                        NLSeg(options: [
                            SegOption(label: l10n.t("普通", "NORMAL"), value: 0),
                            SegOption(label: l10n.t("高", "HIGH"), value: 1),
                            SegOption(label: l10n.t("极高", "VERY HIGH"), value: 2)
                        ], value: $s.postFx)
                    }
                    NLSettingRow(l10n.t("各向异性过滤", "ANISOTROPIC")) {
                        NLSeg(options: [
                            SegOption(label: l10n.t("关", "OFF"), value: 0),
                            SegOption(label: "x4", value: 4),
                            SegOption(label: "x8", value: 8),
                            SegOption(label: "x16", value: 16)
                        ], value: $s.anisotropicFiltering)
                    }
                    NLToggleRow(title: "FXAA", detail: l10n.t("快速边缘抗锯齿", "Fast edge anti-aliasing"), isOn: $s.fxaa)
                    NLSettingRow(l10n.t("车流密度", "TRAFFIC")) {
                        NLSeg(options: [
                            SegOption(label: l10n.t("稀疏", "SPARSE"), value: 0.0),
                            SegOption(label: l10n.t("中等", "MEDIUM"), value: 0.5),
                            SegOption(label: l10n.t("密集", "DENSE"), value: 1.0)
                        ], value: $s.cityDensity)
                    }
                    NLSettingRow(l10n.t("行人密度", "PEDS")) {
                        NLSeg(options: [
                            SegOption(label: l10n.t("稀疏", "SPARSE"), value: 0.0),
                            SegOption(label: l10n.t("中等", "MEDIUM"), value: 0.5),
                            SegOption(label: l10n.t("密集", "DENSE"), value: 1.0)
                        ], value: $s.pedDensity)
                    }
                    NLSettingRow(l10n.t("视距细节", "LOD SCALE")) {
                        NLSeg(options: [
                            SegOption(label: l10n.t("省内存", "LOW"), value: -0.5),
                            SegOption(label: l10n.t("标准", "NORMAL"), value: 0.0),
                            SegOption(label: l10n.t("更远", "FAR"), value: 0.5)
                        ], value: $s.distanceScaling)
                    }
                }

                NLCard(l10n.t("触控与 HUD / TOUCH & HUD", "TOUCH & HUD")) {
                    HStack(spacing: 8) {
                        NLSmallButton(title: l10n.t("HUD 布局编辑器", "HUD LAYOUT EDITOR"), icon: "hand.draw.fill", tint: NL.ice, filled: true) {
                            showingHUDEditor = true
                        }
                        NLSmallButton(title: l10n.t("恢复默认布局", "RESET LAYOUT"), icon: "arrow.uturn.backward", tint: NL.muted) {
                            s.resetLayout()
                        }
                        Spacer(minLength: 0)
                    }
                    NLSettingRow(l10n.t("视角灵敏度", "LOOK SENS")) {
                        HStack(spacing: 8) {
                            Slider(value: $s.touch, in: 0.25...6.0, step: 0.25).tint(NL.acid)
                            Text(String(format: "%.2f×", s.touch))
                                .font(.system(size: 10, weight: .bold, design: .monospaced))
                                .foregroundColor(NL.paper)
                                .frame(width: 46, alignment: .trailing)
                        }
                    }
                    NLSettingRow(l10n.t("瞄准方式", "AIM MODE")) {
                        NLSeg(options: [
                            SegOption(label: l10n.t("点按切换", "TOGGLE"), value: "toggle"),
                            SegOption(label: l10n.t("按住瞄准", "HOLD"), value: "hold")
                        ], value: $s.aimMode)
                    }
                    NLSettingRow(l10n.t("瞄准灵敏度", "AIM SENS")) {
                        HStack(spacing: 8) {
                            Slider(value: $s.aimSensitivity, in: 0.1...3.0, step: 0.1).tint(NL.acid)
                            Text(String(format: "%.2f×", s.aimSensitivity))
                                .font(.system(size: 10, weight: .bold, design: .monospaced))
                                .foregroundColor(NL.paper)
                                .frame(width: 46, alignment: .trailing)
                        }
                    }
                    NLToggleRow(title: l10n.t("开火时自动瞄准", "Aim while firing"), detail: nil, isOn: $s.fireAim)
                    NLSettingRow(l10n.t("按钮透明度", "BUTTON OPACITY")) {
                        HStack(spacing: 8) {
                            Slider(value: $s.buttonOpacity, in: 0.10...0.70, step: 0.02).tint(NL.acid)
                            Text("\(Int(s.buttonOpacity * 100))%")
                                .font(.system(size: 10, weight: .bold, design: .monospaced))
                                .foregroundColor(NL.paper)
                                .frame(width: 46, alignment: .trailing)
                        }
                    }
                    NLToggleRow(title: l10n.t("静音", "Mute audio"), detail: nil, isOn: $s.mute)
                }
            }
            .padding(.horizontal, 14)
            .padding(.vertical, 10)
        }
    }

    // MARK: 04 数据

    private var dataTab: some View {
        ScrollView(.vertical, showsIndicators: false) {
            VStack(alignment: .leading, spacing: 10) {
                NLCard(l10n.t("游戏数据 / GAME DATA", "GAME DATA")) {
                    HStack(spacing: 8) {
                        Image(systemName: importer.ready ? "checkmark.seal.fill" : "exclamationmark.triangle.fill")
                            .foregroundColor(importer.ready ? NL.acid : NL.amber)
                        Text(importer.ready
                             ? l10n.t("游戏数据已就绪，可以启动。", "Game data ready. You can launch.")
                             : l10n.t("尚未安装游戏数据。", "Game data is not installed."))
                            .font(.system(size: 11, weight: .bold))
                            .foregroundColor(NL.paper)
                        Spacer(minLength: 0)
                        NLSmallButton(title: l10n.t("导入 .zip", "IMPORT .ZIP"), icon: "folder.badge.plus", tint: NL.acid, filled: true) {
                            picking = true
                        }
                    }
                    if let p = importer.progress {
                        ProgressView(value: p).tint(NL.acid)
                        Text(l10n.t("正在导入… \(Int(p * 100))%", "Importing… \(Int(p * 100))%"))
                            .font(.system(size: 10, weight: .bold, design: .monospaced))
                            .foregroundColor(NL.acid)
                    }
                    if let e = importer.error {
                        Text(e).font(.system(size: 10, weight: .bold)).foregroundColor(NL.danger)
                    }
                    Text(l10n.t("也可以手动安装：文件 App → 我的 iPhone → NIGHTLINE → 新建 game 文件夹 → 放入解压后的 data 和 b 文件夹。完整数据约 21 GB。",
                                 "Manual install: Files → On My iPhone → NIGHTLINE → create a game folder → put the extracted data and b folders inside. Full data is about 21 GB."))
                        .font(.system(size: 9, weight: .medium))
                        .foregroundColor(NL.muted)
                        .lineSpacing(2)
                }

                NLCard(l10n.t("存档与诊断 / SAVES & LOGS", "SAVES & LOGS")) {
                    HStack(spacing: 8) {
                        NLSmallButton(title: l10n.t("分享 / 备份存档", "SHARE / BACKUP SAVES"), icon: "square.and.arrow.up", tint: NL.ice) {
                            shareSaves()
                        }
                        NLSmallButton(title: l10n.t("分享诊断日志", "SHARE LOGS"), icon: "doc.text", tint: NL.amber) {
                            shareDiagnostics()
                        }
                        Spacer(minLength: 0)
                    }
                    Text(l10n.t("存档位于 文件 App → 我的 iPhone → NIGHTLINE → saves。游戏内通过手机「快速保存」或暂停菜单保存。",
                                 "Saves live in Files → On My iPhone → NIGHTLINE → saves. Save in-game from the phone or the pause menu."))
                        .font(.system(size: 9, weight: .medium))
                        .foregroundColor(NL.muted)
                        .lineSpacing(2)
                }

                NLCard(l10n.t("关于 / ABOUT", "ABOUT")) {
                    VStack(alignment: .leading, spacing: 4) {
                        Text("NIGHTLINE · \(nlAppVersion)")
                            .font(.system(size: 12, weight: .heavy))
                            .foregroundColor(NL.paper)
                        Text(l10n.t("界面：NIGHTLINE 原生 SwiftUI 启动器\n引擎：Muguet，作者 Constantin Clerc (c22dev)，iOSVN 重建，GPL-3.0-or-later\n本项目为开源非官方粉丝项目，与 Rockstar Games / Take-Two 无关，不包含任何游戏资产。",
                                     "UI: NIGHTLINE native SwiftUI launcher\nEngine: Muguet by Constantin Clerc (c22dev), iOSVN rebuild, GPL-3.0-or-later\nUnofficial open-source fan project, not affiliated with Rockstar Games / Take-Two and ships no game assets."))
                            .font(.system(size: 9, weight: .medium))
                            .foregroundColor(NL.muted)
                            .lineSpacing(2)
                    }
                }
            }
            .padding(.horizontal, 14)
            .padding(.vertical, 10)
        }
    }

    // MARK: 底部控制带

    private var console: some View {
        HStack(spacing: 12) {
            HStack(spacing: 12) {
                readout(l10n.t("模式", "MODE"), s.multiplayer ? l10n.t("联机", "ONLINE") : (s.mode == 1 ? l10n.t("剧情", "STORY") : l10n.t("沙盒", "SANDBOX")))
                readout("FPS", "\(s.fps)")
                readout(l10n.t("分辨率", "RES"), "\(Int(s.scale * 100))%")
                readout(l10n.t("纹理", "TEX"), s.textures == 0 ? l10n.t("低", "LOW") : (s.textures == 1 ? l10n.t("中", "MID") : l10n.t("高", "HIGH")))
            }
            Spacer(minLength: 0)
            if let error = error {
                Text(error)
                    .font(.system(size: 10, weight: .bold))
                    .foregroundColor(NL.danger)
                    .lineLimit(2)
                    .multilineTextAlignment(.trailing)
                    .frame(maxWidth: 190, alignment: .trailing)
            }
            if isOverlay {
                Button(action: { resumeAndSave() }) {
                    HStack(spacing: 7) {
                        Image(systemName: "play.fill")
                        Text(l10n.t("返回游戏", "RESUME")).font(.system(size: 15, weight: .heavy)).kerning(0.4)
                    }
                    .foregroundColor(NL.ink)
                    .padding(.horizontal, 20)
                    .frame(height: 44)
                    .background(RoundedRectangle(cornerRadius: 4).fill(NL.acid))
                }
                .buttonStyle(.plain)
            } else {
                Button(action: { playTapped() }) {
                    HStack(spacing: 8) {
                        Image(systemName: importer.ready ? "play.fill" : "arrow.down.circle.fill")
                            .font(.system(size: 13, weight: .bold))
                        Text(importer.ready ? l10n.t("启动游戏", "PLAY") : l10n.t("导入游戏数据", "IMPORT DATA"))
                            .font(.system(size: 15, weight: .heavy))
                            .kerning(0.5)
                        Text(importer.ready ? "START" : ".ZIP")
                            .font(.system(size: 8, weight: .bold, design: .monospaced))
                            .opacity(0.55)
                    }
                    .foregroundColor(NL.ink)
                    .padding(.horizontal, 20)
                    .frame(height: 44)
                    .background(RoundedRectangle(cornerRadius: 4).fill(importer.ready ? NL.acid : NL.amber))
                }
                .buttonStyle(.plain)
                .disabled(launching)
            }
        }
        .padding(.horizontal, 14)
        .frame(height: 68)
        .background(NL.ink2.opacity(0.94))
        .overlay(Rectangle().fill(NL.line).frame(height: 1), alignment: .top)
    }

    private func readout(_ k: String, _ v: String) -> some View {
        VStack(alignment: .leading, spacing: 2) {
            Text(k)
                .font(.system(size: 8, weight: .bold, design: .monospaced))
                .foregroundColor(NL.muted2)
                .kerning(1.0)
            Text(v)
                .font(.system(size: 13, weight: .bold, design: .monospaced))
                .foregroundColor(NL.paper)
                .lineLimit(1)
        }
    }

    // MARK: 启动序列浮层

    private var launchOverlay: some View {
        let lines: [String] = [
            l10n.t("校验游戏数据清单", "VERIFY GAME DATA MANIFEST"),
            l10n.t("写入运行配置 config.json", "WRITE RUNTIME CONFIG"),
            l10n.t("挂载 Metal 渲染管线", "MOUNT METAL PIPELINE"),
            l10n.t("启动 GTA V 引擎", "START GTA V ENGINE")
        ]
        return ZStack {
            NL.ink.opacity(0.97).ignoresSafeArea()
            VStack(alignment: .leading, spacing: 16) {
                HStack(spacing: 10) {
                    Text("NIGHTLINE")
                        .font(.system(size: 22, weight: .heavy))
                        .foregroundColor(NL.paper)
                        .kerning(1.6)
                    Text(l10n.t("启动序列", "LAUNCH SEQUENCE"))
                        .font(.system(size: 9, weight: .bold, design: .monospaced))
                        .foregroundColor(NL.acid)
                        .kerning(1.3)
                }
                VStack(alignment: .leading, spacing: 9) {
                    ForEach(0..<lines.count, id: \.self) { i in
                        HStack(spacing: 8) {
                            Image(systemName: i < launchStep ? "checkmark.circle.fill" : "circle")
                                .font(.system(size: 11, weight: .bold))
                                .foregroundColor(i < launchStep ? NL.acid : NL.muted2)
                            Text(lines[i])
                                .font(.system(size: 11, weight: .medium, design: .monospaced))
                                .foregroundColor(i < launchStep ? NL.paper : NL.muted2)
                            Spacer(minLength: 0)
                            if i == launchStep {
                                Text(l10n.t("进行中", "RUNNING"))
                                    .font(.system(size: 8, weight: .bold, design: .monospaced))
                                    .foregroundColor(NL.amber)
                            } else if i < launchStep {
                                Text("OK")
                                    .font(.system(size: 8, weight: .bold, design: .monospaced))
                                    .foregroundColor(NL.acid)
                            }
                        }
                    }
                }
                .padding(14)
                .frame(width: 420, alignment: .leading)
                .background(RoundedRectangle(cornerRadius: 8).fill(NL.ink2))
                .overlay(RoundedRectangle(cornerRadius: 8).stroke(NL.line, lineWidth: 1))
                ZStack(alignment: .leading) {
                    Capsule().fill(NL.line)
                    Capsule()
                        .fill(NL.acid)
                        .frame(width: max(2, 420 * CGFloat(launchStep) / CGFloat(max(1, lines.count))))
                }
                .frame(width: 420, height: 4)
            }
            .padding(20)
        }
    }

    // MARK: 行为

    private func showAlert(_ title: String, _ message: String) {
        alertTitle = title
        alertMessage = message
        showingAlert = true
    }

    private func resetGraphicsToSafe() {
        resetGraphicsSettings()
        s.fps = 60
        s.scale = 0.5
        s.textures = 0
        s.shadowQuality = 1
        s.shadowDistance = 1.0
        s.reflectionQuality = 1
        s.grassQuality = 0
        s.waterQuality = 0
        s.particleQuality = 0
        s.postFx = 0
        s.anisotropicFiltering = 0
        s.fxaa = true
        s.cityDensity = 0.5
        s.pedDensity = 0.5
        s.distanceScaling = 0.0
        s.deepOptimization = false
        s.promotionSync = false
        do { try s.save() } catch {}
        muguet_reload_settings()
        showAlert(l10n.t("图形已重置", "Graphics Reset"),
                  l10n.t("已恢复安全默认值并清理 settings.xml，可修复非法画质导致的黑屏。",
                          "Safe defaults restored and settings.xml cleared to fix black screens."))
    }

    private func playTapped() {
        if !importer.ready {
            if importer.progress == nil { picking = true }
            return
        }
        start()
    }

    private func resumeAndSave() {
        do { try s.save() } catch {}
        s.applyCustomLayout()
        play()
        muguet_reload_settings()
    }

    private func start() {
        error = nil
        if s.multiplayer && s.roomMode == "join" {
            let digits = s.joinCode.filter { $0.isNumber }
            if digits.isEmpty {
                error = l10n.t("请输入房间码（例如 SP-8621）", "Enter a room code (e.g. SP-8621)")
                tab = 1
                return
            }
        }
        if s.multiplayer && s.roomMode != "lan" && s.server.trimmingCharacters(in: .whitespaces).isEmpty {
            error = l10n.t("请输入联机服务器地址", "Enter a server address")
            tab = 1
            return
        }
        if s.name.trimmingCharacters(in: .whitespaces).isEmpty {
            s.name = "Player" + String(Int.random(in: 100...999))
        }
        do {
            try s.save()
        } catch {
            let msg = error.localizedDescription
            self.error = l10n.t("无法保存设置：", "Could not save settings: ") + msg
            return
        }
        s.applyCustomLayout()
        guard !launching else { return }
        launching = true
        launchStep = 0
        let total = 4
        for i in 1...total {
            DispatchQueue.main.asyncAfter(deadline: .now() + 0.22 * Double(i)) {
                if launching { launchStep = i }
            }
        }
        DispatchQueue.main.asyncAfter(deadline: .now() + 0.22 * Double(total) + 0.25) {
            if launching {
                launching = false
                play()
            }
        }
    }
}

@_cdecl("muguet_physical_memory")
public func muguetPhysicalMemory() -> UInt64 { ProcessInfo.processInfo.physicalMemory }

private final class RefreshHint: NSObject {
    static let shared = RefreshHint()
    var link: CADisplayLink?
    private let condition = NSCondition()
    private var vsyncCount: UInt64 = 0
    var lockedPacingEnabled: Bool = false

    @objc func tick(_ link: CADisplayLink) {
        guard lockedPacingEnabled else { return }
        condition.lock()
        vsyncCount &+= 1
        condition.broadcast()
        condition.unlock()
    }

    func set(_ requested: UInt32, lockedPacing: Bool = false) {
        self.lockedPacingEnabled = lockedPacing
        let screenMax = Float(UIScreen.main.maximumFramesPerSecond)
        let maximum = max(120.0, screenMax)
        let rate = requested == 0 ? maximum : min(maximum, Float(requested))
        if link == nil {
            link = CADisplayLink(target: self, selector: #selector(tick(_:)))
            link?.add(to: .main, forMode: .common)
        }
        if lockedPacing {
            link?.preferredFrameRateRange = CAFrameRateRange(minimum: rate, maximum: rate, preferred: rate)
        } else {
            link?.preferredFrameRateRange = CAFrameRateRange(minimum: min(30, rate), maximum: rate, preferred: rate)
        }
    }

    func waitVsync(timeoutMs: UInt32) -> Bool {
        guard lockedPacingEnabled else { return true }
        condition.lock()
        let current = vsyncCount
        let deadline = Date(timeIntervalSinceNow: Double(timeoutMs) / 1000.0)
        var signaled = false
        while vsyncCount == current {
            if !condition.wait(until: deadline) {
                break
            }
            signaled = true
        }
        condition.unlock()
        return signaled
    }
}

@_cdecl("muguet_set_refresh_rate")
public func muguetSetRefreshRate(_ fps: UInt32) {
    let settings = Settings()
    DispatchQueue.main.async { RefreshHint.shared.set(fps, lockedPacing: settings.promotionSync) }
}

@_cdecl("muguet_wait_vsync")
public func muguetWaitVsync(_ timeoutMs: UInt32) -> Bool {
    return RefreshHint.shared.waitVsync(timeoutMs: timeoutMs)
}

@_cdecl("muguet_open_menu")
public func muguetOpenMenu() {
    DispatchQueue.main.async {
        guard let scene = UIApplication.shared.connectedScenes.first as? UIWindowScene,
              let window = scene.windows.first(where: { $0.isKeyWindow }),
              let root = window.rootViewController else { return }
        var presenter = root
        while let child = presenter.presentedViewController { presenter = child }

        let l = L10n.shared
        let alert = UIAlertController(title: l.t("游戏菜单", "Game Menu"), message: nil, preferredStyle: .alert)
        alert.addAction(UIAlertAction(title: l.t("继续游戏", "Resume"), style: .cancel))

        alert.addAction(UIAlertAction(title: l.t("调整 HUD 按钮布局", "Edit HUD controls"), style: .default, handler: { _ in
            let host = UIHostingController(rootView: HUDEditorView(settings: Settings()))
            host.modalPresentationStyle = .fullScreen
            presenter.present(host, animated: true)
        }))

        let isMp = muguet_is_multiplayer()
        if !isMp {
            alert.addAction(UIAlertAction(title: l.t("作弊码", "Cheat codes"), style: .default, handler: { _ in
                let cheatHost = UIHostingController(rootView: CheatMenuView(onApply: { code in
                    code.withCString { muguet_apply_cheat($0) }
                }))
                cheatHost.modalPresentationStyle = .formSheet
                presenter.present(cheatHost, animated: true)
            }))
        }

        alert.addAction(UIAlertAction(title: l.t("NIGHTLINE 设置与选项", "NIGHTLINE settings"), style: .default, handler: { _ in
            weak var sheet: UIViewController?
            let host = UIHostingController(rootView: LauncherView(isOverlay: true, play: {
                sheet?.dismiss(animated: true)
                muguet_reload_settings()
            }))
            sheet = host
            host.modalPresentationStyle = .fullScreen
            host.isModalInPresentation = true
            presenter.present(host, animated: true)
        }))

        alert.addAction(UIAlertAction(title: l.t("恢复安全图形（修复黑屏）", "Reset graphics (fix black screen)"), style: .destructive, handler: { _ in
            resetGraphicsSettings()
        }))

        alert.addAction(UIAlertAction(title: l.t("退出应用", "Exit app"), style: .destructive, handler: { _ in
            exit(0)
        }))

        presenter.present(alert, animated: true)
    }
}

func resetGraphicsSettings() {
    let folder = configURL.deletingLastPathComponent().appendingPathComponent("saves")
    let fm = FileManager.default
    if let enumerator = fm.enumerator(at: folder, includingPropertiesForKeys: nil) {
        for case let fileURL as URL in enumerator {
            if fileURL.lastPathComponent == "settings.xml" {
                try? fm.removeItem(at: fileURL)
            }
        }
    }
    _ = muguet_reset_game_settings()
    muguet_reload_settings()
}

func shareDiagnostics() {
    let folder = configURL.deletingLastPathComponent()
    let logs = ["muguet-previous.log", "muguet-runtime.log", "muguet-crash.log"].map { folder.appendingPathComponent($0) }
        .filter { FileManager.default.fileExists(atPath: $0.path) }
    guard !logs.isEmpty,
          let scene = UIApplication.shared.connectedScenes.first as? UIWindowScene,
          let window = scene.windows.first(where: { $0.isKeyWindow }),
          let root = window.rootViewController else { return }
    var presenter = root
    while let child = presenter.presentedViewController { presenter = child }
    let sheet = UIActivityViewController(activityItems: logs, applicationActivities: nil)
    if let popover = sheet.popoverPresentationController {
        popover.sourceView = presenter.view
        popover.sourceRect = CGRect(x: presenter.view.bounds.midX, y: presenter.view.bounds.midY, width: 1, height: 1)
    }
    presenter.present(sheet, animated: true)
}

func shareSaves() {
    let folder = configURL.deletingLastPathComponent().appendingPathComponent("saves")
    try? FileManager.default.createDirectory(at: folder, withIntermediateDirectories: true)
    guard let scene = UIApplication.shared.connectedScenes.first as? UIWindowScene,
          let window = scene.windows.first(where: { $0.isKeyWindow }),
          let root = window.rootViewController else { return }
    var presenter = root
    while let child = presenter.presentedViewController { presenter = child }
    let sheet = UIActivityViewController(activityItems: [folder], applicationActivities: nil)
    if let popover = sheet.popoverPresentationController {
        popover.sourceView = presenter.view
        popover.sourceRect = CGRect(x: presenter.view.bounds.midX, y: presenter.view.bounds.midY, width: 1, height: 1)
    }
    presenter.present(sheet, animated: true)
}

func localIPs() -> [String] {
    var out: [String] = []
    var ifs: UnsafeMutablePointer<ifaddrs>?
    guard getifaddrs(&ifs) == 0, let first = ifs else { return ["?"] }
    defer { freeifaddrs(ifs) }
    for p in sequence(first: first, next: { $0.pointee.ifa_next }) {
        guard let a = p.pointee.ifa_addr, a.pointee.sa_family == UInt8(AF_INET) else { continue }
        var host = [CChar](repeating: 0, count: Int(NI_MAXHOST))
        if getnameinfo(a, socklen_t(a.pointee.sa_len), &host, socklen_t(host.count), nil, 0, NI_NUMERICHOST) == 0 {
            let ip = String(cString: host)
            if !ip.hasPrefix("127.") && !out.contains(ip) { out.append(ip) }
        }
    }
    return out.isEmpty ? ["?"] : out
}

@_cdecl("muguet_show_launcher")
public func muguetShowLauncher(_ viewController: UnsafeMutableRawPointer, _ done: @convention(c) () -> Void) {
    let parent = Unmanaged<UIViewController>.fromOpaque(viewController).takeUnretainedValue()
    weak var sheet: UIViewController?
    let host = UIHostingController(rootView: LauncherView(isOverlay: false, play: {
        if let sheet {
            sheet.dismiss(animated: true, completion: { done() })
        } else {
            done()
        }
    }))
    sheet = host
    host.modalPresentationStyle = .fullScreen
    host.isModalInPresentation = true
    parent.present(host, animated: false)
}

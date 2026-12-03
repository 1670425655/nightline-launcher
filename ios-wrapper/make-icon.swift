// 构建期生成 App 图标：底色 + 顶部品牌线 + NL 字样，输出到指定目录。
// 用法：swift make-icon.swift <输出目录>

import Foundation
import CoreGraphics
import CoreText
import ImageIO
import UniformTypeIdentifiers

let outDir = CommandLine.arguments.count > 1 ? CommandLine.arguments[1] : "."

func render(_ px: Int) -> CGImage? {
    let s = CGFloat(px)
    guard let ctx = CGContext(
        data: nil,
        width: px,
        height: px,
        bitsPerComponent: 8,
        bytesPerRow: 0,
        space: CGColorSpaceCreateDeviceRGB(),
        bitmapInfo: CGImageAlphaInfo.premultipliedLast.rawValue
    ) else { return nil }

    // 底色
    ctx.setFillColor(CGColor(red: 0.020, green: 0.027, blue: 0.039, alpha: 1))
    ctx.fill(CGRect(x: 0, y: 0, width: s, height: s))

    // 顶部品牌线
    ctx.setFillColor(CGColor(red: 0.847, green: 1.000, blue: 0.243, alpha: 1))
    ctx.fill(CGRect(x: 0, y: s * 0.885, width: s, height: s * 0.042))

    // 四角刻度
    ctx.setStrokeColor(CGColor(red: 0.918, green: 0.941, blue: 0.910, alpha: 0.35))
    ctx.setLineWidth(max(1, s * 0.008))
    let m = s * 0.09, l = s * 0.07
    for (x, y, dx, dy) in [(m, m, 1.0, 1.0), (s - m, m, -1.0, 1.0), (m, s - m, 1.0, -1.0)] {
        ctx.move(to: CGPoint(x: x, y: y + l * dy))
        ctx.addLine(to: CGPoint(x: x, y: y))
        ctx.addLine(to: CGPoint(x: x + l * dx, y: y))
    }
    ctx.strokePath()

    // NL
    let font = CTFontCreateWithName("Helvetica-Bold" as CFString, s * 0.40, nil)
    let attrs: [NSAttributedString.Key: Any] = [
        NSAttributedString.Key("NSFont"): font,
        NSAttributedString.Key("NSColor"): CGColor(red: 0.918, green: 0.941, blue: 0.910, alpha: 1)
    ]
    let line = CTLineCreateWithAttributedString(
        NSAttributedString(string: "NL", attributes: attrs) as CFAttributedString
    )
    let box = CTLineGetBoundsWithOptions(line, .useOpticalBounds)
    ctx.textPosition = CGPoint(
        x: (s - box.width) / 2 - box.origin.x,
        y: (s - box.height) / 2 - box.origin.y
    )
    CTLineDraw(line, ctx)

    return ctx.makeImage()
}

let targets: [(String, Int)] = [
    ("AppIcon60x60.png", 60),
    ("AppIcon60x60@2x.png", 120),
    ("AppIcon60x60@3x.png", 180)
]

for (name, px) in targets {
    guard let img = render(px) else { continue }
    let url = URL(fileURLWithPath: outDir).appendingPathComponent(name)
    guard let dest = CGImageDestinationCreateWithURL(url as CFURL, UTType.png.identifier as CFString, 1, nil) else { continue }
    CGImageDestinationAddImage(dest, img, nil)
    if CGImageDestinationFinalize(dest) {
        print("icon \(name)")
    }
}

import math
import os
from PIL import Image, ImageDraw, ImageFont

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), ".."))
ASSETS = os.path.join(ROOT, "src", "assets")
OUT_SCE = os.path.join(ROOT, "src", "sce_sys")
OUT_LA = os.path.join(OUT_SCE, "livearea", "contents")
os.makedirs(OUT_LA, exist_ok=True)

FONT_PATH = os.path.join(ASSETS, "monofonto.ttf")


def load_sprite_frame(filename, frame_w, frame_h, idx=0):
    img = Image.open(os.path.join(ASSETS, filename)).convert("RGBA")
    cols = max(1, img.width // frame_w)
    x = (idx % cols) * frame_w
    y = (idx // cols) * frame_h
    return img.crop((x, y, x + frame_w, y + frame_h))


def make_starfield(w, h, glow_center=(0.5, 0.45), glow_color=(24, 52, 96)):
    base = Image.new("RGBA", (w, h), (6, 10, 18, 255))
    # Subtle radial space glow
    px = base.load()
    cx, cy = w * glow_center[0], h * glow_center[1]
    max_d = math.hypot(w * 0.65, h * 0.65)
    for y in range(h):
        dy = y - cy
        for x in range(w):
            d = math.hypot(x - cx, dy) / max_d
            t = max(0.0, 1.0 - d) ** 2.2
            r = int(6 + glow_color[0] * t)
            g = int(10 + glow_color[1] * t)
            b = int(18 + glow_color[2] * t)
            px[x, y] = (r, g, b, 255)

    # Tile stars.png on top
    stars = Image.open(os.path.join(ASSETS, "stars.png")).convert("RGBA")
    # Make black pixels transparent so the subtle space glow shows through
    sdata = stars.getdata()
    stars_alpha = Image.new("RGBA", stars.size)
    stars_alpha.putdata(
        [(r, g, b, 0 if (r < 12 and g < 12 and b < 12) else 255) for r, g, b, a in sdata]
    )
    for ty in range(0, h, stars.height):
        for tx in range(0, w, stars.width):
            base.alpha_composite(stars_alpha, (tx, ty))
    return base


def draw_vortex_logo(img, cx, cy, main_size=92, xe_size=50):
    draw = ImageDraw.Draw(img)
    f_main = ImageFont.truetype(FONT_PATH, main_size)
    f_xe = ImageFont.truetype(FONT_PATH, xe_size)

    main_txt = "VORTEX"
    xe_txt = "XE"
    mb = draw.textbbox((0, 0), main_txt, font=f_main)
    xb = draw.textbbox((0, 0), xe_txt, font=f_xe)
    mw, mh = mb[2] - mb[0], mb[3] - mb[1]
    xw, xh = xb[2] - xb[0], xb[3] - xb[1]
    total_w = mw + xw + 4

    x0 = int(cx - total_w / 2)
    y0 = int(cy - mh / 2)
    xe_x = x0 + mw + 2
    xe_y = y0 + mh - xh + 2

    # Drop shadow scaled to font size
    s1 = max(2, main_size // 20)
    s2 = max(1, main_size // 32)
    for off, col in [((-s1, max(1, s1 // 2)), (30, 45, 70, 255)), ((-s2, max(1, s2 // 2)), (90, 100, 120, 255))]:
        draw.text((x0 + off[0], y0 + off[1]), main_txt, font=f_main, fill=col)
        draw.text((xe_x + off[0], xe_y + off[1]), xe_txt, font=f_xe, fill=(95, 85, 20, 255))

    draw.text((x0, y0), main_txt, font=f_main, fill=(248, 250, 255, 255))
    draw.text((xe_x, xe_y), xe_txt, font=f_xe, fill=(255, 240, 32, 255))


def save_vita_png(img, path, keep_alpha=False):
    if keep_alpha:
        q = img.convert("RGBA").quantize(colors=256, method=Image.Quantize.FASTOCTREE)
    else:
        q = img.convert("RGB").quantize(colors=256, method=Image.Quantize.MEDIANCUT)
    q.save(path, format="PNG", optimize=True)
    print(f"Saved {path} ({q.size}, mode={q.mode}, {os.path.getsize(path)} bytes)")


# Load game sprites
ship_icon = Image.open(os.path.join(ROOT, "icon.png")).convert("RGBA")
asteroid_lg = load_sprite_frame("asteroid_large_82.png", 82, 82, 0)
asteroid_md = load_sprite_frame("asteroid_medium_50.png", 50, 50, 2)
alien_ship = load_sprite_frame("alien_ship.png", 64, 64, 0)
diamond = load_sprite_frame("diamond.png", 32, 32, 0)
star_pw = load_sprite_frame("star.png", 32, 32, 0)

# 1) icon0.png (128x128) - Circular LiveArea bubble icon
icon0 = make_starfield(128, 128, glow_center=(0.5, 0.42), glow_color=(36, 78, 145))
ship_big = ship_icon.resize((72, 72), Image.Resampling.NEAREST)
icon0.alpha_composite(ship_big, ((128 - 72) // 2, 12))
draw_vortex_logo(icon0, 64, 100, main_size=22, xe_size=14)
save_vita_png(icon0, os.path.join(OUT_SCE, "icon0.png"), keep_alpha=False)

# 2) livearea/contents/bg.png (840x500) - LiveArea splash page
bg = make_starfield(840, 500, glow_center=(0.5, 0.38), glow_color=(28, 62, 120))
# Compose game sprites around the edges, leaving center-bottom clear for Start gate
bg.alpha_composite(asteroid_lg.resize((112, 112), Image.Resampling.NEAREST), (55, 58))
bg.alpha_composite(asteroid_md.resize((72, 72), Image.Resampling.NEAREST), (138, 345))
bg.alpha_composite(alien_ship.resize((92, 92), Image.Resampling.NEAREST), (685, 76))
bg.alpha_composite(asteroid_lg.resize((96, 96), Image.Resampling.NEAREST), (675, 330))
bg.alpha_composite(star_pw.resize((44, 44), Image.Resampling.NEAREST), (600, 215))

# Hero ship flying slightly left of logo
ship_hero = ship_icon.resize((88, 88), Image.Resampling.NEAREST).rotate(-18, expand=True, resample=Image.Resampling.NEAREST)
bg.alpha_composite(ship_hero, (118, 175))

# Logo in upper-center
draw_vortex_logo(bg, 420, 150, main_size=98, xe_size=56)

# Subtle subtitle
draw_bg = ImageDraw.Draw(bg)
f_sub = ImageFont.truetype(FONT_PATH, 22)
sub_txt = "ARCADE SPACE SHOOTER"
sb = draw_bg.textbbox((0, 0), sub_txt, font=f_sub)
draw_bg.text(((840 - (sb[2] - sb[0])) // 2, 222), sub_txt, font=f_sub, fill=(140, 200, 255, 255))
save_vita_png(bg, os.path.join(OUT_LA, "bg.png"), keep_alpha=False)

# 3) livearea/contents/startup.png (280x158) - LiveArea Start gate
startup = Image.new("RGBA", (280, 158), (0, 0, 0, 0))
ds = ImageDraw.Draw(startup)
# Rounded dark translucent panel with bright cyan/gold arcade border
ds.rounded_rectangle([8, 22, 272, 136], radius=16, fill=(12, 24, 44, 235), outline=(80, 180, 255, 255), width=3)
ds.rounded_rectangle([14, 28, 266, 130], radius=12, outline=(255, 235, 50, 200), width=1)
ship_sm = ship_icon.resize((52, 52), Image.Resampling.NEAREST)
startup.alpha_composite(ship_sm, (26, 53))
f_btn = ImageFont.truetype(FONT_PATH, 34)
ds.text((92, 46), "LAUNCH", font=f_btn, fill=(255, 255, 255, 255))
f_btn_sub = ImageFont.truetype(FONT_PATH, 18)
ds.text((94, 88), "VORTEX XE", font=f_btn_sub, fill=(255, 240, 48, 255))
save_vita_png(startup, os.path.join(OUT_LA, "startup.png"), keep_alpha=True)

# 4) pic0.png (960x544) - Boot splash screen
pic0 = make_starfield(960, 544, glow_center=(0.5, 0.45), glow_color=(26, 58, 114))
pic0.alpha_composite(asteroid_lg.resize((124, 124), Image.Resampling.NEAREST), (70, 65))
pic0.alpha_composite(alien_ship.resize((104, 104), Image.Resampling.NEAREST), (775, 80))
pic0.alpha_composite(asteroid_md.resize((80, 80), Image.Resampling.NEAREST), (760, 385))
pic0.alpha_composite(ship_icon.resize((96, 96), Image.Resampling.NEAREST), (432, 310))
draw_vortex_logo(pic0, 480, 215, main_size=112, xe_size=64)
save_vita_png(pic0, os.path.join(OUT_SCE, "pic0.png"), keep_alpha=False)

# 5) livearea/contents/template.xml
template_xml = """<?xml version="1.0" encoding="utf-8"?>
<livearea style="a5" format-ver="01.00" content-rev="1">
  <livearea-background>
    <image>bg.png</image>
  </livearea-background>
  <gate>
    <startup-image>startup.png</startup-image>
  </gate>
</livearea>
"""
with open(os.path.join(OUT_LA, "template.xml"), "w", encoding="utf-8", newline="\n") as f:
    f.write(template_xml)
print("Saved template.xml")

import os
from PIL import Image, ImageDraw, ImageFont

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), ".."))
ASSETS = os.path.join(ROOT, "src", "assets")
OUT_PATH = os.path.join(ASSETS, "vita_bezel.png")
FONT_PATH = os.path.join(ASSETS, "monofonto.ttf")

W, H = 960, 544
WIN_W = (544 * 640) // 480  # 725
WIN_X0 = (W - WIN_W) // 2   # 117
WIN_X1 = WIN_X0 + WIN_W     # 842


def load_frame(fn, fw, fh, idx=0):
    im = Image.open(os.path.join(ASSETS, fn)).convert("RGBA")
    cols = max(1, im.width // fw)
    x = (idx % cols) * fw
    y = (idx // cols) * fh
    return im.crop((x, y, x + fw, y + fh))


def draw_panel_bg(img, x0, x1):
    px = img.load()
    w = x1 - x0
    for y in range(H):
        scan = -3 if (y % 3 == 0) else 0
        for x in range(x0, x1):
            t = abs((x - x0) / max(1, w - 1) - 0.5) * 2.0
            v = max(0, int(28 - 8 * t) + scan)
            px[x, y] = (v, v, v, 255)


def draw_ps_icon(draw, kind, cx, cy, r=9):
    draw.ellipse([cx - r - 2, cy - r - 2, cx + r + 2, cy + r + 2],
                 fill=(34, 34, 34, 255), outline=(90, 90, 90, 255), width=1)
    if kind == "cross":
        c = (120, 175, 255, 255)
        d = r - 3
        draw.line([cx - d, cy - d, cx + d, cy + d], fill=c, width=2)
        draw.line([cx - d, cy + d, cx + d, cy - d], fill=c, width=2)
    elif kind == "circle":
        c = (255, 110, 110, 255)
        d = r - 3
        draw.ellipse([cx - d, cy - d, cx + d, cy + d], outline=c, width=2)
    elif kind == "square":
        c = (240, 130, 210, 255)
        d = r - 3
        draw.rectangle([cx - d, cy - d, cx + d, cy + d], outline=c, width=2)
    elif kind == "triangle":
        c = (95, 230, 160, 255)
        d = r - 3
        draw.polygon([(cx, cy - d), (cx - d, cy + d), (cx + d, cy + d)], outline=c, width=2)


def draw_shoulder_icon(draw, text, cx, cy, font):
    draw.rounded_rectangle([cx - 22, cy - 11, cx + 22, cy + 11], radius=6,
                           fill=(38, 38, 38, 255), outline=(107, 37, 37, 255), width=1)
    b = draw.textbbox((0, 0), text, font=font)
    draw.text((cx - (b[2] - b[0]) // 2, cy - (b[3] - b[1]) // 2 - 2), text, font=font, fill=(240, 240, 240, 255))


def draw_dpad_icon(draw, cx, cy):
    col_fill = (38, 38, 38, 255)
    col_out = (160, 160, 160, 255)
    # Vertical bar + horizontal bar
    draw.rectangle([cx - 5, cy - 15, cx + 5, cy + 15], fill=col_fill, outline=col_out, width=1)
    draw.rectangle([cx - 15, cy - 5, cx + 15, cy + 5], fill=col_fill, outline=col_out, width=1)
    draw.rectangle([cx - 4, cy - 4, cx + 4, cy + 4], fill=col_fill)


def draw_centered_text(draw, text, cx, y, font, fill):
    b = draw.textbbox((0, 0), text, font=font)
    draw.text((cx - (b[2] - b[0]) // 2, y), text, font=font, fill=fill)


img = Image.new("RGBA", (W, H), (0, 0, 0, 0))
draw_panel_bg(img, 0, WIN_X0)
draw_panel_bg(img, WIN_X1, W)
draw = ImageDraw.Draw(img)

# Bezel frame rails matching the game's crimson HUD title bar (107, 37, 37)
for offset, col in [(0, (107, 37, 37, 255)), (1, (107, 37, 37, 255)), (2, (68, 22, 22, 255))]:
    draw.line([WIN_X0 - 1 - offset, 0, WIN_X0 - 1 - offset, H - 1], fill=col)
    draw.line([WIN_X1 + offset, 0, WIN_X1 + offset, H - 1], fill=col)

# Outer trim lines
draw.line([4, 14, 4, H - 15], fill=(56, 56, 56, 255))
draw.line([W - 5, 14, W - 5, H - 15], fill=(56, 56, 56, 255))

f_title = ImageFont.truetype(FONT_PATH, 24)
f_xe = ImageFont.truetype(FONT_PATH, 18)
f_hdr = ImageFont.truetype(FONT_PATH, 16)
f_med = ImageFont.truetype(FONT_PATH, 14)
f_small = ImageFont.truetype(FONT_PATH, 12)

lcx = WIN_X0 // 2                   # 58
rcx = WIN_X1 + (W - WIN_X1) // 2    # 901

# ==========================================================
# LEFT PANEL (next to L trigger, D-Pad & Left Stick)
# ==========================================================
draw_shoulder_icon(draw, "L", lcx, 34, f_med)
draw_centered_text(draw, "SHIELD", lcx, 52, f_med, (215, 215, 215, 255))

draw.line([16, 82, WIN_X0 - 18, 82], fill=(107, 37, 37, 255))

# Logo + Ship emblem
draw_centered_text(draw, "VORTEX", lcx - 1, 97, f_title, (85, 85, 85, 255))
draw_centered_text(draw, "VORTEX", lcx, 96, f_title, (255, 255, 255, 255))
draw_centered_text(draw, "XE", lcx, 124, f_xe, (255, 238, 40, 255))

ship = Image.open(os.path.join(ROOT, "icon.png")).convert("RGBA").resize((56, 56), Image.Resampling.NEAREST)
img.alpha_composite(ship, (lcx - 28, 152))

draw.line([16, 224, WIN_X0 - 18, 224], fill=(107, 37, 37, 255))

# D-Pad / Left Stick controls
draw_dpad_icon(draw, lcx, 256)
draw_centered_text(draw, "D-PAD / STICK", lcx, 280, f_small, (255, 238, 40, 255))

draw_centered_text(draw, "TURN", lcx, 310, f_med, (215, 215, 215, 255))
draw_centered_text(draw, "LEFT / RIGHT", lcx, 329, f_small, (165, 165, 165, 255))

draw_centered_text(draw, "THRUST", lcx, 362, f_med, (215, 215, 215, 255))
draw_centered_text(draw, "UP", lcx, 381, f_small, (165, 165, 165, 255))

draw_centered_text(draw, "WEAPON", lcx, 414, f_med, (215, 215, 215, 255))
draw_centered_text(draw, "DOWN", lcx, 433, f_small, (165, 165, 165, 255))

draw.line([16, 470, WIN_X0 - 18, 470], fill=(64, 64, 64, 255))
draw_centered_text(draw, "revirtualis", lcx, H - 30, f_small, (130, 130, 130, 255))

# ==========================================================
# RIGHT PANEL (next to R trigger & Face Buttons)
# ==========================================================
draw_shoulder_icon(draw, "R", rcx, 34, f_med)
draw_centered_text(draw, "THRUST", rcx, 52, f_med, (215, 215, 215, 255))

draw.line([WIN_X1 + 16, 82, W - 16, 82], fill=(107, 37, 37, 255))

draw_centered_text(draw, "BUTTONS", rcx, 96, f_hdr, (255, 238, 40, 255))

face_rows = [
    ("SHOOT",  "cross",    "CROSS",    138),
    ("THRUST", "square",   "SQUARE",   220),
    ("SHIELD", "circle",   "CIRCLE",   302),
    ("WEAPON", "triangle", "TRIANGLE", 384),
]

for lbl, kind, sub, ry in face_rows:
    if ry > 138:
        draw.line([WIN_X1 + 22, ry - 14, W - 22, ry - 14], fill=(54, 54, 54, 255))
    draw_centered_text(draw, lbl, rcx, ry, f_med, (215, 215, 215, 255))
    draw_ps_icon(draw, kind, rcx - 28, ry + 34, r=9)
    draw.text((rcx - 10, ry + 27), sub, font=f_small, fill=(185, 185, 185, 255))

draw.line([WIN_X1 + 22, 470, W - 22, 470], fill=(64, 64, 64, 255))
draw_centered_text(draw, "PS VITA", rcx, H - 30, f_small, (130, 130, 130, 255))

img.save(OUT_PATH, format="PNG", optimize=True)
print(f"Saved {OUT_PATH} ({img.size}, {os.path.getsize(OUT_PATH)} bytes)")

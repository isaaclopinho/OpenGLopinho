"""Renders the HUD texts and overlays into img/hud/ (the engine has no font rendering).

    python tools/make_hud.py

Texts: white serif with a dark outline and a thin red brush line, like the menu's look.
Drawn at the size they are shown on a 1280x720 screen (the HUD scales them with the window).
"""
import os

from PIL import Image, ImageDraw, ImageFilter, ImageFont

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
OUT = os.path.join(ROOT, 'img', 'hud')
FONT = 'C:/Windows/Fonts/georgiab.ttf'
FONT_ITALIC = 'C:/Windows/Fonts/georgiai.ttf'
RED = (196, 30, 24)

OBJECTIVES = {
	'objective_streets': 'Break through the occupied streets',
	'objective_patrol': 'Defeat the patrol',
	'objective_trench': 'Cross the plasma trench',
	'objective_barricade': 'Climb over the barricade',
	'objective_garrison': 'Defeat the garrison',
	'objective_pyramid': 'Enter the pyramid',
	'objective_king': 'Defeat the King',
}
HINTS = {
	'hint_attack': 'K / Left click / X  -  Attack, press again to combo',
	'hint_jump': 'Space / A  -  Jump, hold to jump higher',
	'hint_dodge': 'L / Right click / B  -  Dodge through attacks',
	'hint_plunge': 'Attack in the air  -  Plunging strike',
	'hint_reflect': 'Strike his orbs back at him',
	'hint_stunned': 'He is stunned  -  Strike now!',
	'hint_red': 'Red glow  -  an attack is coming',
}
BANNERS = {
	'banner_shrine': ('Shrine lit', 'You will rise here'),
	'banner_died': ('You fell', 'Rise again...'),
	'banner_cleared': ('Area cleared', ''),
	'banner_king': ('The King', 'Ruler of the conquerors'),
	'banner_phase2': ('He calls his guard', ''),
	'banner_phase3': ('The King is enraged', ''),
	'banner_victory': ('The King has fallen', ''),
}


def outlined_text(draw, xy, text, font, fill=(240, 236, 228, 255), outline=4):
	x, y = xy
	for dx in range(-outline, outline + 1):
		for dy in range(-outline, outline + 1):
			if dx * dx + dy * dy <= outline * outline:
				draw.text((x + dx, y + dy), text, font=font, fill=(10, 4, 4, 230))
	draw.text((x, y), text, font=font, fill=fill)


def brush_line(img, y, x0, x1, thickness=5):
	layer = Image.new('RGBA', img.size, (0, 0, 0, 0))
	d = ImageDraw.Draw(layer)
	for i in range(thickness):
		taper = int((x1 - x0) * 0.04 * abs(i - thickness // 2))
		d.line([(x0 + taper, y + i), (x1 - taper, y + i)], fill=RED + (230,))
	img.alpha_composite(layer.filter(ImageFilter.GaussianBlur(0.8)))


def text_size(font, text):
	box = font.getbbox(text)
	return box[2] - box[0], box[3] - box[1], box[1]


def objective(name, text):
	label_font = ImageFont.truetype(FONT, 18)
	font = ImageFont.truetype(FONT, 30)
	w, h, top = text_size(font, text)
	width, height = w + 60, 92
	img = Image.new('RGBA', (width, height), (0, 0, 0, 0))
	d = ImageDraw.Draw(img)
	outlined_text(d, (30, 8), 'OBJECTIVE', label_font, fill=(214, 64, 52, 255), outline=3)
	outlined_text(d, (30, 34 - top), text, font)
	brush_line(img, 78, 24, width - 24)
	img.save(os.path.join(OUT, name + '.png'))


def hint(name, text):
	font = ImageFont.truetype(FONT, 22)
	w, h, top = text_size(font, text)
	img = Image.new('RGBA', (w + 48, 52), (0, 0, 0, 0))
	bg = Image.new('RGBA', img.size, (0, 0, 0, 0))
	ImageDraw.Draw(bg).rounded_rectangle([4, 4, img.width - 5, img.height - 5], 12, fill=(8, 4, 6, 150))
	img.alpha_composite(bg)
	d = ImageDraw.Draw(img)
	outlined_text(d, (24, (52 - h) // 2 - top), text, font, outline=2)
	img.save(os.path.join(OUT, name + '.png'))


def banner(name, title, subtitle):
	font = ImageFont.truetype(FONT, 64)
	sub_font = ImageFont.truetype(FONT_ITALIC, 26)
	w, h, top = text_size(font, title)
	sw = text_size(sub_font, subtitle)[0] if subtitle else 0
	width = max(w, sw) + 120
	height = 150 if subtitle else 110
	img = Image.new('RGBA', (width, height), (0, 0, 0, 0))
	d = ImageDraw.Draw(img)
	outlined_text(d, ((width - w) // 2, 10 - top), title, font, outline=5)
	brush_line(img, 86, 40, width - 40, 6)
	if subtitle:
		outlined_text(d, ((width - sw) // 2, 104), subtitle, sub_font, fill=(226, 200, 190, 255), outline=3)
	img.save(os.path.join(OUT, name + '.png'))


def counters():
	font = ImageFont.truetype(FONT, 26)
	for n in range(0, 21):
		text = f'Enemies left: {n}'
		w, h, top = text_size(font, text)
		img = Image.new('RGBA', (w + 40, 48), (0, 0, 0, 0))
		d = ImageDraw.Draw(img)
		outlined_text(d, (20, (48 - h) // 2 - top), text, font, fill=(240, 220, 210, 255), outline=3)
		img.save(os.path.join(OUT, f'enemies_{n}.png'))


def vignette():
	size = 256
	img = Image.new('RGBA', (size, size), (0, 0, 0, 0))
	px = img.load()
	for y in range(size):
		for x in range(size):
			dx, dy = (x + 0.5) / size * 2 - 1, (y + 0.5) / size * 2 - 1
			r = (dx * dx + dy * dy) ** 0.5
			a = max(0.0, min(1.0, (r - 0.55) / 0.6)) ** 1.6
			px[x, y] = (150, 0, 0, int(a * 255))
	img.save(os.path.join(OUT, 'damage_vignette.png'))


def controls():
	"""The controls line of the main menu and the loading screen (img/menu/controls.png)."""
	font = ImageFont.truetype(FONT, 19)
	text = 'Move: WASD / left stick    Jump: Space / A    Attack: K / click / X    Dodge: L / right click / B    Pause: Esc / Start'
	img = Image.new('RGBA', (1280, 50), (0, 0, 0, 0))
	d = ImageDraw.Draw(img)
	w, h, top = text_size(font, text)
	outlined_text(d, ((1280 - w) // 2, (50 - h) // 2 - top), text, font, outline=2)
	img.save(os.path.join(ROOT, 'img', 'menu', 'controls.png'))


def plain(name, rgba):
	Image.new('RGBA', (4, 4), rgba).save(os.path.join(OUT, name + '.png'))


if __name__ == '__main__':
	os.makedirs(OUT, exist_ok=True)
	for k, v in OBJECTIVES.items():
		objective(k, v)
	for k, v in HINTS.items():
		hint(k, v)
	for k, (t, s) in BANNERS.items():
		banner(k, t, s)
	counters()
	vignette()
	plain('black', (0, 0, 0, 255))
	controls()
	print('HUD images written to', OUT)

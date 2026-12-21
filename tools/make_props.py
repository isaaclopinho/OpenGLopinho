"""Generates the level's box props: a unit box model (-1..1) per material, with
procedural textures, into models/<name>/ (same conventions as the other models).

    python tools/make_props.py

crate         wooden crate (frame, planks, cross brace)
stone_block   dark stone bricks (barricades, shrine lanterns, arena pillars)
lacquer       vermilion lacquered wood (torii gates)
lacquer_black black lacquer (torii top beams)
plasma        the occupiers' plasma floor: dark, with a glowing magenta flow (emissive)
barrier       red energy wall of the arenas (emissive)
lantern_light warm paper light of the shrine lanterns (emissive)
"""
import os

import numpy as np
from PIL import Image, ImageDraw, ImageFilter

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
N = 512
RNG = np.random.default_rng(11)


def noise(scale, octaves=4, seed=0):
	rng = np.random.default_rng(seed)
	total = np.zeros((N, N))
	amp, norm = 1.0, 0
	for o in range(octaves):
		cells = max(2, int(scale * 2 ** o))
		grid = rng.random((cells + 1, cells + 1))
		grid[-1, :] = grid[0, :]
		grid[:, -1] = grid[:, 0]
		img = Image.fromarray((grid * 255).astype(np.uint8)).resize((N, N), Image.BICUBIC)
		total += amp * np.asarray(img, float) / 255
		norm += amp
		amp *= 0.5
	return total / norm


def to_img(rgb):
	return Image.fromarray(np.clip(rgb * 255, 0, 255).astype(np.uint8), 'RGB')


def crate():
	grain = noise(3, 5, 1)
	streaks = np.sin(np.linspace(0, 60, N)[None, :] + grain * 6) * 0.5 + 0.5
	wood = np.array([0.42, 0.27, 0.14]) * (0.75 + 0.35 * streaks[..., None] * grain[..., None])
	img = to_img(wood)
	d = ImageDraw.Draw(img)
	for i in range(1, 4):  # plank gaps
		y = i * N // 4
		d.line([(0, y), (N, y)], fill=(40, 24, 12), width=5)
	frame = 46
	dark = (78, 50, 26)
	for r in (0, N - frame):
		d.rectangle([0, r, N, r + frame], fill=dark)
		d.rectangle([r, 0, r + frame, N], fill=dark)
	d.line([(frame, frame), (N - frame, N - frame)], fill=dark, width=40)
	for x, y in [(23, 23), (N - 23, 23), (23, N - 23), (N - 23, N - 23)]:  # nails
		d.ellipse([x - 6, y - 6, x + 6, y + 6], fill=(30, 30, 32))
	return img.filter(ImageFilter.GaussianBlur(0.6)), None


def stone():
	base = noise(4, 5, 2)
	col = np.array([0.30, 0.29, 0.30]) * (0.7 + 0.5 * base[..., None])
	img = to_img(col)
	d = ImageDraw.Draw(img)
	rows = 4
	h = N // rows
	for r in range(rows):
		y = r * h
		d.line([(0, y), (N, y)], fill=(25, 24, 26), width=6)
		off = (r % 2) * N // 4
		for c in range(3):
			x = (off + c * N // 2) % N
			d.line([(x, y), (x, y + h)], fill=(25, 24, 26), width=6)
	moss = noise(6, 3, 3)
	arr = np.asarray(img, float) / 255
	arr = arr * (1 - 0.25 * (moss > 0.62)[..., None]) + np.array([0.12, 0.16, 0.08]) * 0.25 * (moss > 0.62)[..., None]
	return to_img(arr).filter(ImageFilter.GaussianBlur(0.7)), None


def lacquer(color):
	grain = noise(2, 5, 4)
	col = np.array(color) * (0.85 + 0.25 * grain[..., None])
	return to_img(col), None


def plasma():
	flow = noise(3, 5, 5)
	veins = np.abs(np.sin(flow * 18))
	glow = np.clip(1 - veins * 3, 0, 1) ** 1.5
	base = np.array([0.08, 0.02, 0.06]) + np.array([0.2, 0.05, 0.15]) * flow[..., None]
	emit = glow[..., None] * np.array([1.0, 0.15, 0.7]) + 0.12 * np.array([0.6, 0.05, 0.4])
	return to_img(base), to_img(emit)


def barrier():
	y = np.linspace(0, 1, N)[:, None] * np.ones((1, N))
	x = np.ones((N, 1)) * np.linspace(0, 1, N)[None, :]
	hexes = (np.abs(np.sin(x * 40 + np.floor(y * 20) * 1.57)) < 0.08) | (np.abs(np.sin(y * 62.8)) < 0.06)
	n = noise(4, 3, 6)
	emit = np.array([1.0, 0.12, 0.08]) * (0.35 + 0.4 * n[..., None] + 0.6 * hexes[..., None])
	return to_img(emit * 0.4), to_img(emit)


def lantern_light():
	n = noise(3, 3, 7)
	col = np.array([1.0, 0.72, 0.38]) * (0.8 + 0.2 * n[..., None])
	img = to_img(col)
	d = ImageDraw.Draw(img)
	for i in range(1, 4):
		d.line([(i * N // 4, 0), (i * N // 4, N)], fill=(70, 40, 20), width=8)
	d.line([(0, N // 2), (N, N // 2)], fill=(70, 40, 20), width=8)
	return img, img


# --- unit box with per-face UVs (0..1 on every face)
FACES = [  # normal, u axis, v axis
	((1, 0, 0), (0, 0, -1), (0, 1, 0)),
	((-1, 0, 0), (0, 0, 1), (0, 1, 0)),
	((0, 1, 0), (1, 0, 0), (0, 0, -1)),
	((0, -1, 0), (1, 0, 0), (0, 0, 1)),
	((0, 0, 1), (1, 0, 0), (0, 1, 0)),
	((0, 0, -1), (-1, 0, 0), (0, 1, 0)),
]


def box_arrays():
	pos, nor, uv, idx = [], [], [], []
	for f, (n, u, v) in enumerate(FACES):
		n, u, v = np.array(n), np.array(u), np.array(v)
		for cu, cv in [(-1, -1), (1, -1), (1, 1), (-1, 1)]:
			pos.append(n + u * cu + v * cv)
			nor.append(n)
			uv.append(((cu + 1) / 2, (cv + 1) / 2))
		b = f * 4
		idx += [b, b + 1, b + 2, b, b + 2, b + 3]
	return np.array(pos), np.array(nor), np.array(uv), idx


def write_dae(path, name, has_emissive):
	pos, nor, uv, idx = box_arrays()
	flat = lambda a: ' '.join(f'{v:g}' for v in np.asarray(a).ravel())
	p = ' '.join(f'{i} {i} {i}' for i in idx)
	emission_image = f'''
    <image id="{name}_emissive" name="{name}_emissive"><init_from>{name}_emissive.png</init_from></image>''' if has_emissive else ''
	emission_param = f'''
        <newparam sid="{name}_emissive-surface"><surface type="2D"><init_from>{name}_emissive</init_from></surface></newparam>
        <newparam sid="{name}_emissive-sampler"><sampler2D><source>{name}_emissive-surface</source></sampler2D></newparam>''' if has_emissive else ''
	emission = f'<texture texture="{name}_emissive-sampler"/>' if has_emissive else '<color sid="emission">0 0 0 1</color>'
	dae = f'''<?xml version="1.0" encoding="utf-8"?>
<!-- generated by tools/make_props.py -->
<COLLADA xmlns="http://www.collada.org/2005/11/COLLADASchema" version="1.4.1">
  <asset><unit name="meter" meter="1"/><up_axis>Y_UP</up_axis></asset>
  <library_images>
    <image id="{name}_diffuse" name="{name}_diffuse"><init_from>{name}_diffuse.png</init_from></image>{emission_image}
  </library_images>
  <library_effects>
    <effect id="{name}-effect">
      <profile_COMMON>
        <newparam sid="{name}_diffuse-surface"><surface type="2D"><init_from>{name}_diffuse</init_from></surface></newparam>
        <newparam sid="{name}_diffuse-sampler"><sampler2D><source>{name}_diffuse-surface</source></sampler2D></newparam>{emission_param}
        <technique sid="common">
          <phong>
            <emission>{emission}</emission>
            <diffuse><texture texture="{name}_diffuse-sampler"/></diffuse>
            <specular><color sid="specular">0.2 0.2 0.2 1</color></specular>
            <shininess><float sid="shininess">20</float></shininess>
          </phong>
        </technique>
      </profile_COMMON>
    </effect>
  </library_effects>
  <library_materials>
    <material id="{name}-material" name="{name}"><instance_effect url="#{name}-effect"/></material>
  </library_materials>
  <library_geometries>
    <geometry id="{name}-mesh" name="{name}">
      <mesh>
        <source id="{name}-positions"><float_array id="{name}-positions-array" count="{pos.size}">{flat(pos)}</float_array>
          <technique_common><accessor source="#{name}-positions-array" count="{len(pos)}" stride="3"><param name="X" type="float"/><param name="Y" type="float"/><param name="Z" type="float"/></accessor></technique_common></source>
        <source id="{name}-normals"><float_array id="{name}-normals-array" count="{nor.size}">{flat(nor)}</float_array>
          <technique_common><accessor source="#{name}-normals-array" count="{len(nor)}" stride="3"><param name="X" type="float"/><param name="Y" type="float"/><param name="Z" type="float"/></accessor></technique_common></source>
        <source id="{name}-uv"><float_array id="{name}-uv-array" count="{uv.size}">{flat(uv)}</float_array>
          <technique_common><accessor source="#{name}-uv-array" count="{len(uv)}" stride="2"><param name="S" type="float"/><param name="T" type="float"/></accessor></technique_common></source>
        <vertices id="{name}-vertices"><input semantic="POSITION" source="#{name}-positions"/></vertices>
        <triangles material="{name}-material" count="{len(idx) // 3}">
          <input semantic="VERTEX" source="#{name}-vertices" offset="0"/>
          <input semantic="NORMAL" source="#{name}-normals" offset="1"/>
          <input semantic="TEXCOORD" source="#{name}-uv" offset="2" set="0"/>
          <p>{p}</p>
        </triangles>
      </mesh>
    </geometry>
  </library_geometries>
  <library_visual_scenes>
    <visual_scene id="Scene" name="Scene">
      <node id="{name}" name="{name}" type="NODE">
        <instance_geometry url="#{name}-mesh" name="{name}">
          <bind_material><technique_common><instance_material symbol="{name}-material" target="#{name}-material"/></technique_common></bind_material>
        </instance_geometry>
      </node>
    </visual_scene>
  </library_visual_scenes>
  <scene><instance_visual_scene url="#Scene"/></scene>
</COLLADA>
'''
	with open(path, 'w', encoding='utf-8', newline='\n') as f:
		f.write(dae)


PROPS = {
	'crate': crate,
	'stone_block': stone,
	'lacquer': lambda: lacquer((0.78, 0.16, 0.08)),
	'lacquer_black': lambda: lacquer((0.08, 0.07, 0.07)),
	'plasma': plasma,
	'barrier': barrier,
	'lantern_light': lantern_light,
}

if __name__ == '__main__':
	for name, make in PROPS.items():
		folder = os.path.join(ROOT, 'models', name)
		os.makedirs(folder, exist_ok=True)
		diffuse, emissive = make()
		diffuse.save(os.path.join(folder, f'{name}_diffuse.png'))
		if emissive is not None:
			emissive.save(os.path.join(folder, f'{name}_emissive.png'))
		write_dae(os.path.join(folder, f'{name}.dae'), name, emissive is not None)
		print('wrote', folder)

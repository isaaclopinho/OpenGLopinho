"""Generates the cube-map skies of the game into img/skybox/<name>/.

    python tools/make_skies.py [size]

blood_moon: the occupied town at night: indigo sky, red haze over the rooftops, drifting
            clouds lit from below by the fires, and a huge red moon ahead (towards the pyramid).
eclipse:    the king's throne on top of the pyramid: near space, dense stars, a black sun
            with a burning red corona and violet aurora streaks.

Faces are written in the order the engine loads them (right, left, top, bottom, back, front =
+X, -X, +Y, -Y, +Z, -Z) with OpenGL's cube-map orientation. The player starts looking at +Z.
"""
import os
import sys

import numpy as np
from PIL import Image

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
SIZE = int(sys.argv[1]) if len(sys.argv) > 1 else 1024
FACES = ['right', 'left', 'top', 'bottom', 'back', 'front']


def face_directions(face, n):
	c = (np.arange(n) + 0.5) / n * 2 - 1
	s, t = np.meshgrid(c, c)  # s: columns (left to right), t: rows (top to bottom)
	one = np.ones_like(s)
	d = {
		'right': (one, -t, -s),
		'left': (-one, -t, s),
		'top': (s, one, t),
		'bottom': (s, -one, -t),
		'back': (s, -t, one),
		'front': (-s, -t, -one),
	}[face]
	v = np.stack(d, axis=-1)
	return v / np.linalg.norm(v, axis=-1, keepdims=True)


# --- noise (value noise on 3D directions, smooth and seamless across faces)
RNG = np.random.default_rng(7)
PERM = RNG.permutation(256)
PERM = np.concatenate([PERM, PERM])
GRAD = RNG.random(256)


def hash3(x, y, z):
	return GRAD[PERM[(PERM[(PERM[x & 255] + y) & 255] + z) & 255]]


def value_noise(p):
	pi = np.floor(p).astype(np.int64)
	f = p - pi
	f = f * f * (3 - 2 * f)
	out = 0
	for dx in (0, 1):
		for dy in (0, 1):
			for dz in (0, 1):
				w = (f[..., 0] if dx else 1 - f[..., 0]) * (f[..., 1] if dy else 1 - f[..., 1]) * (f[..., 2] if dz else 1 - f[..., 2])
				out = out + w * hash3(pi[..., 0] + dx, pi[..., 1] + dy, pi[..., 2] + dz)
	return out


def fbm(p, octaves=5):
	total, amp, norm = 0, 0.5, 0
	for _ in range(octaves):
		total = total + amp * value_noise(p)
		norm += amp
		p = p * 2.03 + 17.1
		amp *= 0.5
	return total / norm


def stars(d, density, size):
	"""Point stars: hashed cells on a fine grid of the direction."""
	p = d * size
	cell = np.floor(p).astype(np.int64)
	h = hash3(cell[..., 0], cell[..., 1], cell[..., 2])
	h2 = hash3(cell[..., 0] + 31, cell[..., 1] + 7, cell[..., 2] + 13)
	centre = cell + 0.25 + 0.5 * np.stack([h2, hash3(cell[..., 0] + 3, cell[..., 1], cell[..., 2]), hash3(cell[..., 0], cell[..., 1] + 5, cell[..., 2])], -1)
	dist = np.linalg.norm(p - centre, axis=-1)
	on = h > 1 - density
	bright = (h - (1 - density)) / density
	return np.where(on, np.clip(1 - dist / 0.35, 0, 1) ** 2 * (0.4 + 0.6 * bright), 0)


def smoothstep(a, b, x):
	t = np.clip((x - a) / (b - a), 0, 1)
	return t * t * (3 - 2 * t)


def disc(d, centre, radius, soft):
	centre = np.array(centre, float)
	centre /= np.linalg.norm(centre)
	ang = np.arccos(np.clip(d @ centre, -1, 1))
	return ang, 1 - smoothstep(radius - soft, radius + soft, ang)


def blood_moon(d):
	y = d[..., 1]
	h = np.clip(y, -1, 1)
	zenith = np.array([0.02, 0.015, 0.06])
	mid = np.array([0.10, 0.03, 0.10])
	horizon = np.array([0.55, 0.08, 0.05])
	t = smoothstep(-0.05, 0.55, h)[..., None]
	col = horizon * (1 - t) + mid * t
	col = col * (1 - smoothstep(0.3, 1.0, h)[..., None]) + zenith * smoothstep(0.3, 1.0, h)[..., None]

	# red glow of the burning town on the horizon, stronger ahead
	ahead = np.clip(d[..., 2], 0, 1)
	glow = np.exp(-np.abs(h) * 9) * (0.6 + 0.6 * ahead)
	col = col + glow[..., None] * np.array([0.65, 0.12, 0.04])

	# stars, fading into the haze
	s = stars(d, 0.06, 260) + 0.5 * stars(d, 0.15, 520)
	col = col + (s * smoothstep(0.08, 0.5, h))[..., None] * np.array([0.9, 0.85, 1.0])

	# the moon, ahead and high
	ang, m = disc(d, (0.18, 0.42, 1.0), 0.16, 0.004)
	surface = 0.75 + 0.25 * fbm(d * 18, 4)
	moon = np.array([0.95, 0.22, 0.12]) * surface[..., None]
	col = col * (1 - m[..., None]) + moon * m[..., None]
	halo = np.exp(-np.maximum(ang - 0.16, 0) * 9) * (1 - m)
	col = col + halo[..., None] * np.array([0.5, 0.08, 0.05])

	# clouds drifting across, lit red from below, hiding stars and part of the moon
	c = fbm(d / np.maximum(y[..., None] + 0.25, 0.08) * 1.4 + np.array([3.0, 0, 1.0]), 5)
	cover = smoothstep(0.52, 0.78, c) * smoothstep(-0.02, 0.12, y) * (1 - smoothstep(0.55, 0.9, y))
	cloud = np.array([0.12, 0.03, 0.05]) + np.array([0.35, 0.06, 0.03]) * np.exp(-np.maximum(y, 0) * 4)[..., None]
	col = col * (1 - 0.85 * cover[..., None]) + cloud * (0.85 * cover[..., None])

	# below the horizon: the dark land under the haze
	below = smoothstep(0.0, -0.2, y)[..., None]
	col = col * (1 - below) + np.array([0.08, 0.02, 0.02]) * below
	return col


def eclipse(d):
	y = d[..., 1]
	col = np.zeros(d.shape[:-1] + (3,)) + np.array([0.01, 0.005, 0.02])
	# nebula
	n = fbm(d * 2.2 + 5, 5)
	neb = smoothstep(0.45, 0.85, n)
	col = col + neb[..., None] * np.array([0.22, 0.03, 0.12]) + (smoothstep(0.6, 0.95, fbm(d * 4 + 9, 4)) * 0.6)[..., None] * np.array([0.10, 0.02, 0.18])
	# dense stars
	s = stars(d, 0.10, 300) + 0.6 * stars(d, 0.2, 700)
	col = col + s[..., None] * np.array([1.0, 0.92, 0.95])
	# black sun with corona, ahead and high
	ang, m = disc(d, (0.0, 0.55, 1.0), 0.13, 0.002)
	streak = 0.7 + 0.6 * fbm(np.stack([np.arctan2(d[..., 0], d[..., 2]) * 6, ang * 2, np.zeros_like(ang)], -1), 4)
	corona = np.exp(-np.maximum(ang - 0.13, 0) * 14) * streak
	col = col + (corona * (1 - m))[..., None] * np.array([1.0, 0.22, 0.08])
	ring = np.exp(-np.abs(ang - 0.132) * 300) * (1 - m * 0.0)
	col = col + ring[..., None] * np.array([1.0, 0.75, 0.55])
	col = col * (1 - m[..., None]) + np.array([0.0, 0.0, 0.0]) * m[..., None]
	# violet aurora bands low in the sky
	a = fbm(np.stack([np.arctan2(d[..., 0], d[..., 2]) * 3, y * 8, np.zeros_like(y)], -1) + 2, 4)
	band = np.exp(-((y - 0.18) / 0.12) ** 2) * smoothstep(0.45, 0.8, a)
	col = col + band[..., None] * np.array([0.35, 0.05, 0.45])
	# the summit's horizon: red light from the burning world below
	col = col + (np.exp(-np.abs(y) * 12))[..., None] * np.array([0.45, 0.06, 0.04])
	below = smoothstep(0.0, -0.25, y)[..., None]
	col = col * (1 - below) + np.array([0.05, 0.01, 0.01]) * below
	return col


def write(name, fn):
	out = os.path.join(ROOT, 'img', 'skybox', name)
	os.makedirs(out, exist_ok=True)
	for face in FACES:
		col = fn(face_directions(face, SIZE))
		col = np.clip(col, 0, 1) ** (1 / 1.1)
		img = Image.fromarray((col * 255 + 0.5).astype(np.uint8), 'RGB')
		img.save(os.path.join(out, face + '.png'), optimize=True)
	print('wrote', out)


if __name__ == '__main__':
	write('blood_moon', blood_moon)
	write('eclipse', eclipse)

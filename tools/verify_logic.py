#!/usr/bin/env python3
# Host-side checks for the slider mapping and presets mirrored from the C module.
MIN_RATIO = 1.0
MAX_RATIO = 4.0
SLIDER_LEFT = 52
SLIDER_RIGHT = 508

def value_from_x(x: int) -> float:
    x = max(SLIDER_LEFT, min(SLIDER_RIGHT, x))
    t = (x - SLIDER_LEFT) / 456.0
    return max(MIN_RATIO, min(MAX_RATIO, MIN_RATIO + t * (MAX_RATIO - MIN_RATIO)))

cases = [
    (SLIDER_LEFT, 1.0),
    (SLIDER_RIGHT, 4.0),
    (SLIDER_LEFT + 228, 2.5),
    (-100, 1.0),
    (999, 4.0),
]
for x, expected in cases:
    actual = value_from_x(x)
    assert abs(actual - expected) < 1e-6, (x, expected, actual)
    print(f'PASS slider x={x} -> {actual:.2f}:1')

presets = {'4:3': 4/3, '16:9': 16/9, '21:9': 21/9, '32:9': 32/9}
for name, ratio in presets.items():
    assert MIN_RATIO <= ratio <= MAX_RATIO
    print(f'PASS preset {name} -> {ratio:.6f}:1')

assert MAX_RATIO > 2.5
print('PASS range is wider than previous 2.50:1 cap')
print('All slider/preset logic checks passed.')

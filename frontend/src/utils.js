export const clamp = (num, min, max) => Math.min(max, Math.max(min, num));

export const toHex = (num) =>
  clamp(Math.round(num), 0, 255).toString(16).padStart(2, "0").toUpperCase();

export const lerp = (a, b, dt) => a + (b - a) * dt;

export const mod = (n, d) => ((n % d) + d) % d;

export const colorString = (color) =>
  "#" + toHex(color.red) + toHex(color.green) + toHex(color.blue);

export const rgbToHsv = ({ red, green, blue }) => {
  const r = red / 255;
  const g = green / 255;
  const b = blue / 255;

  const xMax = Math.max(r, g, b);
  const xMin = Math.min(r, g, b);

  const v = xMax;
  const c = xMax - xMin;

  let h;
  if (c === 0) h = 0;
  else if (v === r) h = 60 * mod((g - b) / c, 6);
  else if (v === g) h = 60 * ((b - r) / c + 2);
  else if (v === b) h = 60 * ((r - g) / c + 4);
  else h = 0;

  const s = v === 0 ? 0 : c / v;

  return { h, s, v };
};

export const hsvToRgb = ({ h, s, v }) => {
  const f = (n) => {
    const k = mod(n + h / 60, 6);

    return clamp(
      Math.round(255 * (v - v * s * Math.max(0, Math.min(k, 4 - k, 1)))),
      0,
      255
    );
  };

  return { red: f(5), green: f(3), blue: f(1) };
};

export const hsvInterp = (hsv1, hsv2, dt) => {
  const cwAngle = hsv2.h > hsv1.h ? hsv2.h - hsv1.h : hsv2.h + 360 - hsv1.h;
  const ccwAngle = 360 - cwAngle;
  const isCw = cwAngle < ccwAngle;

  return {
    h: mod(lerp(hsv1.h, hsv1.h + (isCw ? cwAngle : -1 * ccwAngle), dt), 360),
    s: lerp(hsv1.s, hsv2.s, dt),
    v: lerp(hsv1.v, hsv2.v, dt),
  };
};

export const rgbHsvInterp = (rgb1, rgb2, dt) => {
  return hsvToRgb(hsvInterp(rgbToHsv(rgb1), rgbToHsv(rgb2), dt));
};

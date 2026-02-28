import { lerp, rgbHsvInterp } from "./utils";

export const Colors = {
  RED: {
    name: "Red",
    red: 255,
    green: 0,
    blue: 0,
  },
  GREEN: {
    name: "Green",
    red: 0,
    green: 255,
    blue: 0,
  },
  BLUE: {
    name: "Blue",
    red: 0,
    green: 0,
    blue: 255,
  },
  CYAN: {
    name: "Cyan",
    red: 0,
    green: 255,
    blue: 255,
  },
  MAGENTA: {
    name: "Magenta",
    red: 255,
    green: 0,
    blue: 255,
  },
  YELLOW: {
    name: "Yellow",
    red: 255,
    green: 255,
    blue: 0,
  },
  WHITE: {
    name: "White",
    red: 255,
    green: 255,
    blue: 255,
  },
  BLACK: {
    name: "Black",
    red: 0,
    green: 0,
    blue: 0,
  },
};

export const TransitionTypes = {
  HOLD: {
    name: "Hold Color",
    animation: (dt, { color }) => color,
  },
  FADE_TO_NEXT: {
    name: "Fade to Next Color",
    animation: (
      dt,
      { color, duration, transitionDuration },
      { color: nextColor = Colors.BLACK }
    ) => {
      if (dt < duration - transitionDuration) return color;

      const transitionDt =
        (dt - duration + transitionDuration) / transitionDuration;

        return {
          red: lerp(color.red, nextColor.red, transitionDt),
          green: lerp(color.green, nextColor.green, transitionDt),
          blue: lerp(color.blue, nextColor.blue, transitionDt),
        };
    // console.log(rgbHsvInterp(color, nextColor, transitionDt))

      return rgbHsvInterp(color, nextColor, transitionDt);
    },
  },
};

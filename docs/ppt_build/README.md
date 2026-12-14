# Slide build

Scripts that make `docs/TSP_Presentation.pptx`.

- `shot.py` opens the GUI, runs Greedy Edge on 30 cities and saves a screenshot.
  It needs Pillow: `python shot.py gui.png`
- `build.js` builds the slides with pptxgenjs: `npm install`, then `npm run build`.
  It loads `apply_theme.js` from the folder in the `SKILL_DIR` environment variable.

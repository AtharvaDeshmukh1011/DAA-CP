const pptxgen = require("pptxgenjs");
const fs = require("fs");
const path = require("path");
const { applyTheme } = require(process.env.SKILL_DIR + "/scripts/apply_theme.js");

const THEME = {
  name: "TSP Ink",
  headFontFace: "Cambria",
  bodyFontFace: "Calibri",
  colors: {
    dk1: "1B2430", lt1: "FFFFFF", dk2: "5B6573", lt2: "EEF1F5",
    accent1: "E8962E", accent2: "2E9E6B", accent3: "D64545",
    accent4: "7B5EA7", accent5: "3A86C8", accent6: "8B93A1",
    hlink: "3A86C8", folHlink: "7B5EA7",
  },
};
const HEX = THEME.colors;

const pres = new pptxgen();
pres.layout = "LAYOUT_16x9"; // 10 x 5.625
pres.theme = { headFontFace: THEME.headFontFace, bodyFontFace: THEME.bodyFontFace };
pres.title = "Travelling Salesperson Problem";
const C = pres.SchemeColor;

pres.defineSlideMaster({
  title: "Title Dark",
  background: { color: C.text1 },
  objects: [
    { placeholder: { options: { name: "title", type: "title", x: 0.6, y: 1.55, w: 5.2, h: 1.5,
        fontSize: 40, bold: true, color: C.background1, valign: "bottom", align: "left", margin: 0 }, text: "" } },
    { placeholder: { options: { name: "body", type: "body", x: 0.6, y: 3.2, w: 5.4, h: 0.8, align: "left",
        fontSize: 16, color: C.background2, valign: "top", margin: 0 }, text: "" } },
  ],
});
pres.defineSlideMaster({
  title: "Content",
  background: { color: C.background1 },
  objects: [
    { placeholder: { options: { name: "title", type: "title", x: 0.5, y: 0.35, w: 9, h: 0.7,
        fontSize: 30, bold: true, color: C.text1, valign: "middle", align: "left", margin: 0 }, text: "" } },
  ],
  slideNumber: { x: 9.2, y: 5.2, w: 0.4, h: 0.3, fontSize: 10, color: C.text2 },
});

const txt = (s, t, o) => s.addText(t, { isTextBox: true, margin: 0, fontSize: 14, color: C.text1, ...o });

// ---------- 1. Title ----------
{
  const s = pres.addSlide({ masterName: "Title Dark" });
  s.addText("Travelling Salesperson Problem", { placeholder: "title" });
  s.addText("Exact and approximate algorithms, animated step by step", { placeholder: "body" });
  txt(s, [
    { text: "Guide: Dr. Vijaykumar Bidve", options: { bold: true, color: C.background1, breakLine: true } },
    { text: "Atharva Deshmukh (69, 12414224)  ·  Abijit Khajuria (12, 12410341)  ·  Anirudha Abhisheki (10, 12414083)", options: { breakLine: true } },
    { text: "Dept. of Computer Engineering, Vishwakarma Institute of Technology, Pune" },
  ], { x: 0.6, y: 4.3, w: 8.8, h: 0.85, fontSize: 11, color: C.accent6, valign: "top", paraSpaceAfter: 3 });
  // decorative tour drawn as the app draws it
  const P = [[6.6,1.2],[7.9,0.9],[9.1,1.6],[8.8,2.9],[9.3,4.1],[8.1,4.7],[6.9,4.2],[7.4,3.0],[6.3,2.4]];
  P.forEach((p, i) => {
    const q = P[(i + 1) % P.length];
    s.addShape(pres.shapes.LINE, { x: Math.min(p[0], q[0]), y: Math.min(p[1], q[1]),
      w: Math.abs(q[0] - p[0]) || 0.001, h: Math.abs(q[1] - p[1]) || 0.001,
      flipH: (q[0] < p[0]) !== (q[1] < p[1]), line: { color: C.accent2, width: 2 } });
  });
  P.forEach((p, i) => s.addShape(pres.shapes.OVAL, { x: p[0] - 0.09, y: p[1] - 0.09, w: 0.18, h: 0.18,
    fill: { color: i === 0 ? C.accent1 : C.background1 }, line: { type: "none" } }));
}

// ---------- 2. Why it is hard ----------
{
  const s = pres.addSlide({ masterName: "Content" });
  s.addText("Every extra city multiplies the work", { placeholder: "title" });
  txt(s, [
    { text: "The problem", options: { bold: true, fontSize: 16, breakLine: true } },
    { text: "Visit every city exactly once, return to the start, and keep the total distance as short as possible.", options: { breakLine: true } },
    { text: " ", options: { breakLine: true, fontSize: 8 } },
    { text: "Why it is hard", options: { bold: true, fontSize: 16, breakLine: true } },
    { text: "TSP is NP-hard. With n cities there are (n − 1)! / 2 different tours, so checking them all stops being possible very quickly." },
  ], { x: 0.5, y: 1.4, w: 4.0, h: 3.2, valign: "top", paraSpaceAfter: 4 });

  const rows = [["5", "cities", "12", "tours"], ["10", "cities", "181,440", "tours"], ["20", "cities", "6 × 10¹⁶", "tours"]];
  rows.forEach((r, i) => {
    const y = 1.35 + i * 1.15;
    s.addShape(pres.shapes.ROUNDED_RECTANGLE, { x: 5.0, y, w: 4.5, h: 0.95, rectRadius: 0.08,
      fill: { color: C.background2 }, line: { type: "none" } });
    txt(s, [{ text: r[0], options: { bold: true, fontSize: 26 } }, { text: "  " + r[1], options: { fontSize: 13, color: C.text2 } }],
      { x: 5.25, y, w: 1.6, h: 0.95, valign: "middle" });
    txt(s, [{ text: r[2], options: { bold: true, fontSize: 26, color: i === 2 ? C.accent3 : C.text1 } },
            { text: "  " + r[3], options: { fontSize: 13, color: C.text2 } }],
      { x: 6.9, y, w: 2.5, h: 0.95, valign: "middle" });
  });
}

// ---------- 3. Four algorithms ----------
{
  const s = pres.addSlide({ masterName: "Content" });
  s.addText("Four algorithms, two different trade-offs", { placeholder: "title" });
  const cards = [
    ["Brute Force", "EXACT", "O(n!)", "Try every order of the cities and keep the shortest tour.", C.accent3],
    ["Held-Karp (DP)", "EXACT", "O(n² · 2ⁿ)", "Store the best path for each subset of cities and each end city. Re-use it instead of recomputing.", C.accent4],
    ["Nearest Neighbour", "APPROXIMATE", "O(n²)", "From the current city, always go to the closest city not yet visited.", C.accent5],
    ["Greedy Edge", "APPROXIMATE", "O(n² log n)", "Take the shortest edges first. Skip an edge if it closes a cycle early or gives a city three edges (union-find).", C.accent2],
  ];
  cards.forEach((c, i) => {
    const x = 0.5 + (i % 2) * 4.6, y = 1.3 + Math.floor(i / 2) * 1.95;
    s.addShape(pres.shapes.ROUNDED_RECTANGLE, { x, y, w: 4.4, h: 1.75, rectRadius: 0.08,
      fill: { color: C.background2 }, line: { type: "none" } });
    s.addShape(pres.shapes.OVAL, { x: x + 0.3, y: y + 0.33, w: 0.2, h: 0.2, fill: { color: c[4] }, line: { type: "none" } });
    txt(s, c[0], { x: x + 0.65, y: y + 0.22, w: 2.2, h: 0.4, fontSize: 17, bold: true, fontFace: "Cambria" });
    txt(s, c[2], { x: x + 2.75, y: y + 0.22, w: 1.4, h: 0.4, fontSize: 14, bold: true, color: c[4], align: "right" });
    txt(s, c[1], { x: x + 0.65, y: y + 0.6, w: 2.5, h: 0.25, fontSize: 10, color: C.text2, charSpacing: 1.5 });
    txt(s, c[3], { x: x + 0.65, y: y + 0.9, w: 3.5, h: 0.75, fontSize: 13, valign: "top" });
  });
}

// ---------- 4. Architecture ----------
{
  const s = pres.addSlide({ masterName: "Content" });
  s.addText("How the pieces fit together", { placeholder: "title" });
  const boxes = [
    ["Python GUI", "CustomTkinter window.\nYou place cities and pick an algorithm."],
    ["C++ solver", "solver.exe runs the real algorithm and prints one JSON line per step."],
    ["Animation", "A background thread reads the steps. The canvas draws them every 30 ms."],
  ];
  boxes.forEach((b, i) => {
    const x = 0.5 + i * 3.15;
    s.addShape(pres.shapes.ROUNDED_RECTANGLE, { x, y: 1.4, w: 2.7, h: 1.9, rectRadius: 0.08,
      fill: { color: i === 1 ? C.text1 : C.background2 }, line: { type: "none" } });
    txt(s, (i + 1).toString(), { x: x + 0.25, y: 1.55, w: 0.5, h: 0.4, fontSize: 20, bold: true, color: C.accent1 });
    txt(s, b[0], { x: x + 0.25, y: 1.95, w: 2.3, h: 0.4, fontSize: 17, bold: true, fontFace: "Cambria",
      color: i === 1 ? C.background1 : C.text1 });
    txt(s, b[1], { x: x + 0.25, y: 2.4, w: 2.25, h: 0.85, fontSize: 12, valign: "top",
      color: i === 1 ? C.background2 : C.text1 });
    if (i < 2) s.addShape(pres.shapes.RIGHT_ARROW, { x: x + 2.78, y: 2.2, w: 0.3, h: 0.3,
      fill: { color: C.accent6 }, line: { type: "none" } });
  });
  txt(s, "cities on stdin  →  JSON steps on stdout", { x: 0.5, y: 3.45, w: 9, h: 0.3, fontSize: 12,
    color: C.text2, italic: true, align: "center" });
  const pts = [
    ["One source of truth.", " The GUI never re-implements an algorithm, so the animation shows the tested C++ code."],
    ["Quality check.", " Every tour is compared with an MST lower bound (Prim's), because no tour can be shorter than the MST."],
  ];
  txt(s, pts.flatMap((p, i) => [
    { text: p[0], options: { bold: true } },
    { text: p[1], options: { breakLine: i < pts.length - 1 } },
  ]), { x: 0.5, y: 3.95, w: 9, h: 1.0, fontSize: 13, valign: "top", paraSpaceAfter: 6 });
}

// ---------- 5. Screenshot ----------
{
  const s = pres.addSlide({ masterName: "Content" });
  s.addText("The visualiser in action", { placeholder: "title" });
  const img = path.join(__dirname, "gui.png");
  const h = 3.95, w = h * 1375 / 900; // 6.03
  s.addImage({ path: img, x: 0.5, y: 1.2, w, h, altText: "TSP Visualizer after a Greedy Edge run on 30 cities" });
  const notes = [
    ["Live steps", "Accepted edges in green, rejected ones in red, with arrows and distances."],
    ["Stats", "Length, run time, MST lower bound and step count after each run."],
    ["Safe limits", "Brute Force stops at 10 cities, Held-Karp at 20."],
  ];
  notes.forEach((n, i) => {
    const y = 1.25 + i * 1.3;
    txt(s, n[0], { x: 6.85, y, w: 2.65, h: 0.35, fontSize: 15, bold: true, fontFace: "Cambria", color: C.accent1 });
    txt(s, n[1], { x: 6.85, y: y + 0.38, w: 2.65, h: 0.8, fontSize: 12, valign: "top" });
  });
}

// ---------- 6. Results ----------
{
  const s = pres.addSlide({ masterName: "Content" });
  s.addText("Exact is optimal but slow; greedy stays close", { placeholder: "title" });
  s.addChart(pres.charts.BAR, [{ name: "Above optimal", labels: ["Held-Karp", "Greedy Edge", "Nearest Neighbour"], values: [0, 10.3, 12.4] }], {
    x: 0.4, y: 1.25, w: 5.0, h: 3.5, barDir: "bar",
    showTitle: true, title: "% longer than the optimal tour (n = 15)", titleFontSize: 13, titleColor: HEX.dk1, titleFontFace: "+mn-lt",
    chartColors: [HEX.accent2, HEX.accent2, HEX.accent5],
    showValue: true, dataLabelPosition: "outEnd", dataLabelFormatCode: '0.0"%"', dataLabelFontSize: 12, dataLabelColor: HEX.dk1, dataLabelFontFace: "+mn-lt",
    catAxisLabelColor: HEX.dk1, catAxisLabelFontSize: 12, catAxisLabelFontFace: "+mn-lt",
    valAxisHidden: true, valGridLine: { style: "none" }, catGridLine: { style: "none" }, showLegend: false,
    valAxisMaxVal: 15, barGapWidthPct: 60,
  });
  const stats = [
    ["1,150 ms  vs  10 ms", "Brute Force vs Held-Karp at 10 cities: same answer, about 100× faster."],
    ["67 s", "Held-Karp at 20 cities. Each extra city roughly doubles the time."],
    ["< 1 ms", "Both greedy methods at 20 cities."],
  ];
  stats.forEach((st, i) => {
    const y = 1.3 + i * 1.15;
    txt(s, st[0], { x: 5.8, y, w: 3.8, h: 0.45, fontSize: 24, bold: true, fontFace: "Cambria", color: i === 1 ? C.accent3 : C.text1 });
    txt(s, st[1], { x: 5.8, y: y + 0.47, w: 3.8, h: 0.5, fontSize: 12, color: C.text2, valign: "top" });
  });
  txt(s, "Chart: average over 20 random instances. Times: one random instance, including streaming every step to the GUI.", {
    x: 0.5, y: 5.05, w: 8.5, h: 0.3, fontSize: 10, color: C.text2 });
}

// ---------- 7. SDG mapping ----------
{
  const s = pres.addSlide({ masterName: "Content" });
  s.addText("SDG mapping", { placeholder: "title" });
  const hdr = ["SDG", "Goal", "Average", "How the project maps to it"].map(h => ({ text: h, options: { bold: true, color: HEX.lt1, fill: { color: HEX.dk1 } } }));
  s.addTable([hdr,
    [{text:"4",options:{bold:true,color:"FFFFFF",fill:{color:"C5192D"},align:"center",fontSize:16}},{text:"Quality Education",options:{bold:true}},{text:"4.17",options:{align:"center",bold:true}},"Step-by-step visualiser teaches algorithm design and analysis skills."],
    [{text:"9",options:{bold:true,color:"FFFFFF",fill:{color:"FD6925"},align:"center",fontSize:16}},{text:"Industry, Innovation & Infrastructure",options:{bold:true}},{text:"4.33",options:{align:"center",bold:true}},"Route optimisation for logistics, PCB drilling and chip design; open research on exact vs heuristic trade-offs."],
    [{text:"11",options:{bold:true,color:"FFFFFF",fill:{color:"FD9D24"},align:"center",fontSize:16}},{text:"Sustainable Cities & Communities",options:{bold:true}},{text:"4.50",options:{align:"center",bold:true}},"Shorter bus, delivery and waste-collection routes reduce congestion in cities."],
    [{text:"13",options:{bold:true,color:"FFFFFF",fill:{color:"3F7E44"},align:"center",fontSize:16}},{text:"Climate Action",options:{bold:true}},{text:"4.33",options:{align:"center",bold:true}},"Fewer kilometres driven means less fuel and CO₂; Greedy Edge is within ~10% of optimal in under 1 ms."]
  ], { x: 0.5, y: 1.3, w: 9, colW: [0.8, 2.2, 1.1, 4.9], fontSize: 12, fontFace: "Calibri", color: HEX.dk1,
       border: { type: "solid", pt: 0.75, color: "C9CED6" }, valign: "middle", rowH: [0.4, 0.75, 0.75, 0.75, 0.75], margin: 0.08 });
}

// ---------- 8. SDG performance matrix ----------
{
  const s = pres.addSlide({ masterName: "Content" });
  s.addText("SDG performance matrix", { placeholder: "title" });
  const hdr = ["SDG / Quality Factor","Environment","Sustainability","Safety","Security","Ethics","Cost","Average"].map((h,i) => ({ text: h, options: { bold: true, color: HEX.lt1, fill: { color: HEX.dk1 }, align: i ? "center" : "left" } }));
  s.addTable([hdr,
    [{text:'SDG 1 – No Poverty',options:{align:"left",bold:false}},{text:"0"},{text:"0"},{text:"0"},{text:"0"},{text:"0"},{text:"0"},{text:"0.00",options:{bold:true,color:HEX.dk1}}],
    [{text:'SDG 2 – Zero Hunger',options:{align:"left",bold:false}},{text:"0"},{text:"0"},{text:"0"},{text:"0"},{text:"0"},{text:"0"},{text:"0.00",options:{bold:true,color:HEX.dk1}}],
    [{text:'SDG 3 – Good Health & Well-being',options:{align:"left",bold:false}},{text:"0"},{text:"0"},{text:"0"},{text:"0"},{text:"0"},{text:"0"},{text:"0.00",options:{bold:true,color:HEX.dk1}}],
    [{text:'SDG 4 – Quality Education',options:{align:"left",bold:true}},{text:"3"},{text:"4"},{text:"4"},{text:"4"},{text:"5"},{text:"5"},{text:"4.17",options:{bold:true,color:HEX.accent2}}],
    [{text:'SDG 5 – Gender Equality',options:{align:"left",bold:false}},{text:"0"},{text:"0"},{text:"0"},{text:"0"},{text:"0"},{text:"0"},{text:"0.00",options:{bold:true,color:HEX.dk1}}],
    [{text:'SDG 6 – Clean Water & Sanitation',options:{align:"left",bold:false}},{text:"0"},{text:"0"},{text:"0"},{text:"0"},{text:"0"},{text:"0"},{text:"0.00",options:{bold:true,color:HEX.dk1}}],
    [{text:'SDG 7 – Affordable & Clean Energy',options:{align:"left",bold:false}},{text:"3"},{text:"3"},{text:"1"},{text:"1"},{text:"2"},{text:"3"},{text:"2.17",options:{bold:true,color:HEX.dk1}}],
    [{text:'SDG 8 – Decent Work & Economic Growth',options:{align:"left",bold:false}},{text:"1"},{text:"2"},{text:"1"},{text:"1"},{text:"2"},{text:"3"},{text:"1.67",options:{bold:true,color:HEX.dk1}}],
    [{text:'SDG 9 – Industry, Innovation & Infrastructure',options:{align:"left",bold:true}},{text:"4"},{text:"5"},{text:"4"},{text:"4"},{text:"4"},{text:"5"},{text:"4.33",options:{bold:true,color:HEX.accent2}}],
    [{text:'SDG 10 – Reduced Inequalities',options:{align:"left",bold:false}},{text:"0"},{text:"0"},{text:"0"},{text:"0"},{text:"0"},{text:"0"},{text:"0.00",options:{bold:true,color:HEX.dk1}}],
    [{text:'SDG 11 – Sustainable Cities & Communities',options:{align:"left",bold:true}},{text:"5"},{text:"5"},{text:"4"},{text:"4"},{text:"4"},{text:"5"},{text:"4.50",options:{bold:true,color:HEX.accent2}}],
    [{text:'SDG 12 – Responsible Consumption & Production',options:{align:"left",bold:false}},{text:"4"},{text:"4"},{text:"1"},{text:"1"},{text:"3"},{text:"4"},{text:"2.83",options:{bold:true,color:HEX.dk1}}],
    [{text:'SDG 13 – Climate Action',options:{align:"left",bold:true}},{text:"5"},{text:"5"},{text:"4"},{text:"4"},{text:"4"},{text:"4"},{text:"4.33",options:{bold:true,color:HEX.accent2}}],
    [{text:'SDG 14 – Life Below Water',options:{align:"left",bold:false}},{text:"0"},{text:"0"},{text:"0"},{text:"0"},{text:"0"},{text:"0"},{text:"0.00",options:{bold:true,color:HEX.dk1}}],
    [{text:'SDG 15 – Life on Land',options:{align:"left",bold:false}},{text:"0"},{text:"0"},{text:"0"},{text:"0"},{text:"0"},{text:"0"},{text:"0.00",options:{bold:true,color:HEX.dk1}}],
    [{text:'SDG 16 – Peace, Justice & Strong Institutions',options:{align:"left",bold:false}},{text:"0"},{text:"0"},{text:"0"},{text:"0"},{text:"0"},{text:"0"},{text:"0.00",options:{bold:true,color:HEX.dk1}}],
    [{text:'SDG 17 – Partnerships for the Goals',options:{align:"left",bold:false}},{text:"0"},{text:"1"},{text:"0"},{text:"1"},{text:"2"},{text:"2"},{text:"1.00",options:{bold:true,color:HEX.dk1}}]
  ], { x: 0.5, y: 1.05, w: 9, colW: [3.0, 0.95, 1.0, 0.75, 0.8, 0.7, 0.7, 1.1], fontSize: 8.5, fontFace: "Calibri", color: HEX.dk1, align: "center",
       border: { type: "solid", pt: 0.5, color: "C9CED6" }, valign: "middle", rowH: 0.215, margin: [0, 0.05, 0, 0.05] });
  txt(s, "Scale 0–5 (0 = not applicable, 5 = strong contribution). Average = mean of the six factors. Strongest links in green.", {
    x: 0.5, y: 5.2, w: 8.5, h: 0.25, fontSize: 10, color: C.text2 });
}

(async () => {
  const out = path.join(__dirname, "..", "TSP_Presentation.pptx");
  await pres.writeFile({ fileName: out });
  await applyTheme(out, THEME);
  console.log("wrote", out);
})();

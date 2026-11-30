import { $, esc, download, chart } from "./common.mjs";
import { fixture, validateTrace, summary } from "./model.mjs";
let packets = fixture(),
  at = 0,
  layer = "all",
  timer = null;
const stop = () => {
  clearInterval(timer);
  timer = null;
  $("play").textContent = "Play replay";
};
function render() {
  const p = packets[at],
    s = summary(packets.slice(0, at + 1));
  $("scrub").max = packets.length - 1;
  $("scrub").value = at;
  $("position").textContent = `${at + 1} / ${packets.length}`;
  $("progress").textContent = `${at + 1} packets inspected`;
  $("stats").innerHTML =
    `<div><strong>${s.total.toFixed(2)} ms</strong><span>Cumulative execution</span></div><div><strong>${s.mean.toFixed(2)} ms</strong><span>Mean latency</span></div><div><strong>${s.flags}</strong><span>Flagged packets</span></div>`;
  $("chart").innerHTML = chart(
    [
      { values: packets.map((p) => p.latency_ms), color: "#49634f", width: 2 },
      {
        values: packets.slice(0, at + 1).map((p) => p.latency_ms),
        total: packets.length,
        color: "#d8ffaf",
      },
    ],
    {
      max: Math.max(1, ...packets.map((p) => p.latency_ms)) * 1.15,
      xLabel: `Packets 1–${packets.length}`,
      yLabel: "Execution latency · ms",
      xMin: 1,
      xMax: Math.max(2, packets.length),
      xTicks: [1, packets.length],
    },
  );
  $("detail").innerHTML =
    `<strong>${esc(p.layer)}</strong> / ${esc(p.device)}<br>Shape [${p.shape.join(", ")}] · ${esc(p.dtype)}<br>${p.latency_ms.toFixed(3)} ms · ${p.sparsity.toFixed(1)}% sparsity · max ${p.max.toFixed(2)}`;
  $("tree").innerHTML = ["all", ...new Set(packets.map((p) => p.layer))]
    .map(
      (l) =>
        `<button data-layer="${esc(l)}" aria-pressed="${layer === l}">${l === "all" ? "▧ All operations" : esc(l)}</button>`,
    )
    .join("");
  $("filter-label").textContent = layer === "all" ? "All operations" : layer;
  $("packets").innerHTML = packets
    .slice(0, at + 1)
    .map((p, i) => ({ p, i }))
    .filter(({ p }) => layer === "all" || p.layer === layer)
    .reverse()
    .map(
      ({ p, i }) =>
        `<tr class="${i === at ? "selected" : ""}"><td><button data-packet="${i}" aria-label="Inspect packet ${i + 1}">${i + 1}</button></td><td>${esc(p.layer)}</td><td>${esc(p.device)}</td><td>${p.latency_ms.toFixed(3)} ms</td><td>${p.max.toFixed(2)}</td></tr>`,
    )
    .join("");
  $("anomalies").innerHTML =
    packets
      .slice(0, at + 1)
      .map((p, i) => ({ p, i }))
      .filter(({ p }) => p.max > 8 || p.device === "CPU")
      .slice(-8)
      .reverse()
      .map(
        ({ p, i }) =>
          `<div class="flag">#${i + 1} ${esc(p.layer)}<br>${p.max > 8 ? "Activation max exceeds 8" : "CPU fallback"} · ${p.latency_ms.toFixed(3)} ms</div>`,
      )
      .join("") || "<p>No flags up to this packet.</p>";
}
$("play").onclick = () => {
  if (timer) {
    stop();
    return;
  }
  if (at === packets.length - 1) at = 0;
  $("play").textContent = "Pause replay";
  timer = setInterval(() => {
    at = Math.min(at + 1, packets.length - 1);
    render();
    if (at === packets.length - 1) stop();
  }, 200);
};
$("scrub").oninput = (e) => {
  stop();
  at = +e.target.value;
  render();
};
$("tree").onclick = (e) => {
  const b = e.target.closest("[data-layer]");
  if (b) {
    layer = b.dataset.layer;
    render();
  }
};
$("packets").onclick = (e) => {
  const b = e.target.closest("[data-packet]");
  if (b) {
    stop();
    at = +b.dataset.packet;
    render();
  }
};
$("reset").onclick = () => {
  stop();
  packets = fixture();
  at = 0;
  layer = "all";
  $("mode").textContent = "Synthetic fixture · no model connected";
  $("error").textContent = "";
  render();
};
$("export").onclick = () =>
  download(
    "layerscope-trace.json",
    JSON.stringify({ provenance: $("mode").textContent, packets }, null, 2),
    "application/json",
  );
$("import").onchange = async (e) => {
  stop();
  try {
    const file = e.target.files[0];
    if (!file) return;
    if (file.size > 2000000) throw Error("Trace must be smaller than 2 MB.");
    packets = validateTrace(JSON.parse(await file.text()));
    at = 0;
    layer = "all";
    $("mode").textContent = "User-imported trace · provenance unverified";
    $("error").textContent = "";
    render();
  } catch (err) {
    $("error").textContent = err.message;
  }
  e.target.value = "";
};
render();

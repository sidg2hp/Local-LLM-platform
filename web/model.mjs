export function fixture() {
  return Array.from({ length: 48 }, (_, i) => ({
    layer: `layers.${Math.floor(i / 3) % 8}.${["attn", "mlp", "norm"][i % 3]}`,
    device: i % 17 === 0 ? "CPU" : "GPU",
    latency_ms: +(
      0.25 +
      Math.abs(Math.sin(i * 1.73)) * 1.7 +
      (i % 17 === 0 ? 2 : 0)
    ).toFixed(3),
    max: +(2 + Math.abs(Math.cos(i * 1.3)) * 7).toFixed(2),
    sparsity: 50 + (i % 10),
    shape: [1, 32, 4096],
    dtype: "float16",
  }));
}
export function validateTrace(data) {
  const rows = Array.isArray(data) ? data : data?.packets;
  if (!Array.isArray(rows) || !rows.length || rows.length > 2000)
    throw Error(
      "Provide 1–2000 JSON packets. Export the fixture for an example.",
    );
  return rows.map((p, i) => {
    if (
      !p ||
      typeof p.layer !== "string" ||
      p.layer.length > 120 ||
      !["CPU", "GPU"].includes(p.device) ||
      !Number.isFinite(p.latency_ms) ||
      p.latency_ms < 0 ||
      p.latency_ms > 1e6 ||
      !Number.isFinite(p.max) ||
      !Number.isFinite(p.sparsity) ||
      p.sparsity < 0 ||
      p.sparsity > 100 ||
      !Array.isArray(p.shape) ||
      !p.shape.length ||
      p.shape.length > 8 ||
      !p.shape.every((n) => Number.isInteger(n) && n > 0 && n < 1e8) ||
      typeof p.dtype !== "string" ||
      p.dtype.length > 40
    )
      throw Error(
        `Invalid packet ${i + 1}. Expected layer, CPU/GPU device, finite latency_ms, max, sparsity (0–100), positive shape, dtype.`,
      );
    return {
      layer: p.layer,
      device: p.device,
      latency_ms: p.latency_ms,
      max: p.max,
      sparsity: p.sparsity,
      shape: p.shape,
      dtype: p.dtype,
    };
  });
}
export function summary(rows) {
  return {
    total: rows.reduce((s, p) => s + p.latency_ms, 0),
    mean: rows.length
      ? rows.reduce((s, p) => s + p.latency_ms, 0) / rows.length
      : 0,
    flags: rows.filter((p) => p.max > 8 || p.device === "CPU").length,
  };
}

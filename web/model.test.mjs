import test from "node:test";
import assert from "node:assert/strict";
import { fixture, validateTrace, summary } from "./model.mjs";
test("trace validation preserves valid exports and rejects malformed inputs", () => {
  assert.deepEqual(validateTrace({ packets: fixture() }), fixture());
  assert.throws(() => validateTrace([]));
  assert.throws(() =>
    validateTrace([{ ...fixture()[0], latency_ms: Infinity }]),
  );
  assert.throws(() => validateTrace([{ ...fixture()[0], shape: [-1] }]));
});
test("summary counts anomaly packets once", () => {
  assert.deepEqual(
    summary([
      { latency_ms: 2, max: 9, device: "CPU" },
      { latency_ms: 4, max: 1, device: "GPU" },
    ]),
    { total: 6, mean: 3, flags: 1 },
  );
});

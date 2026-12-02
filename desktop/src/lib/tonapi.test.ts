/*
 * Copyright (C) 2026 lovlydev.
 * SPDX-License-Identifier: AGPL-3.0-only
 *
 * This file is part of Gramix.
 *
 * See LICENSE for details.
 */

import { afterEach, expect, it, vi } from "vitest";
import { fetchRatesRaw } from "./tonapi";

afterEach(() => vi.unstubAllGlobals());

it("accepts a complete public API response", async () => {
  vi.stubGlobal("fetch", async () => new Response('{"ok":true}'));
  expect(await fetchRatesRaw()).toEqual({ ok: true });
});

it("cancels oversized streams without a Content-Length header", async () => {
  const cancel = vi.fn();
  const stream = new ReadableStream<Uint8Array>({
    pull(controller) { controller.enqueue(new Uint8Array(64 * 1024)); },
    cancel,
  });
  vi.stubGlobal("fetch", async () => new Response(stream));
  await expect(fetchRatesRaw()).rejects.toThrow(/OpenTonAPI/);
  expect(cancel).toHaveBeenCalledOnce();
});

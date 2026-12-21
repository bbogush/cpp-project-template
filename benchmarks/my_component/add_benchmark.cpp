/*  Copyright (C) 2026 cpp-project-template project
 *  This program is free software; you can redistribute it and/or modify
 *  it under the terms of the Apache License Version 2.0.
 */

#include "my_component/my_component.h"

#include <benchmark/benchmark.h>

#include <algorithm>
#include <chrono>
#include <cstddef>
#include <vector>

// Google Benchmark requires this signature.
// cppcheck-suppress constParameterCallback
static void add_benchmark(benchmark::State &state)
{
    const project::my_component::MyComponent component;
    int a = 1;
    int b = 2;

    // The loop variable only drives the iterations, which is Google Benchmark's idiom.
    // NOLINTNEXTLINE(clang-analyzer-deadcode.DeadStores)
    for (auto _ : state) {
        // Hide the operands from the optimizer so the call is not folded away
        benchmark::DoNotOptimize(a);
        benchmark::DoNotOptimize(b);
        int sum = component.add(a, b);
        benchmark::DoNotOptimize(sum);
    }
}

BENCHMARK(add_benchmark);

static void add_benchmark_p50_p99(benchmark::State &state)
{
    const project::my_component::MyComponent component;
    int a = 1;
    int b = 2;

    std::vector<std::chrono::nanoseconds::rep> samples;
    samples.reserve(static_cast<size_t>(state.max_iterations));

    // The loop variable only drives the iterations, which is Google Benchmark's idiom.
    // NOLINTNEXTLINE(clang-analyzer-deadcode.DeadStores)
    for (auto _ : state) {
        const auto start = std::chrono::steady_clock::now();

        // Hide the operands from the optimizer so the call is not folded away
        benchmark::DoNotOptimize(a);
        benchmark::DoNotOptimize(b);

        int sum = component.add(a, b);

        benchmark::DoNotOptimize(sum);

        const auto end = std::chrono::steady_clock::now();

        samples.push_back(
            std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count());
    }

    // Calculate percentiles P50 and P99
    if (!samples.empty()) {
        std::sort(samples.begin(), samples.end());
        const auto percentile = [&samples](double p) {
            const auto index = static_cast<size_t>(p * static_cast<double>(samples.size() - 1));
            return static_cast<double>(samples[index]);
        };
        state.counters["P50_ns"] = percentile(0.50);
        state.counters["P99_ns"] = percentile(0.99);
    }
}

BENCHMARK(add_benchmark_p50_p99);
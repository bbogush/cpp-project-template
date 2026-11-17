/*  Copyright (C) 2026 cpp-project-template project
 *  This program is free software; you can redistribute it and/or modify
 *  it under the terms of the Apache License Version 2.0.
 */

#include "my_component.h"

#include <thread>

namespace project::my_component {

// cppcheck-suppress functionStatic
int MyComponent::add(int a, int b) const
{
    // Simulate some heavy computation
    const auto until = std::chrono::steady_clock::now() + std::chrono::microseconds(1);
    while (std::chrono::steady_clock::now() < until) {}

    return a + b;
}

} // namespace project::my_component

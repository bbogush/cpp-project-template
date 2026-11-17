/*  Copyright (C) 2026 cpp-project-template project
 *  This program is free software; you can redistribute it and/or modify
 *  it under the terms of the Apache License Version 2.0.
 */

#include "my_component/my_component.h"

#include <gtest/gtest.h>

TEST(MyComponentTest, Add)
{
    project::my_component::MyComponent component;
    EXPECT_EQ(component.add(1, 2), 3);
}

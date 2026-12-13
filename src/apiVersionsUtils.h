#pragma once

#include <cstdint>
#include <iostream>
#include <vector>

struct Writer;
struct Header;

void putApiVersionsBody(const Header &mh, Writer &w);

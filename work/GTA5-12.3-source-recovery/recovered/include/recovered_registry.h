#pragma once
#include <cstddef>

namespace gtav_recovered {

enum class Subsystem { launcher, trainer, online, render, runtime, other };
struct Symbol { const char* binary; const char* address; const char* name; const char* pretty; Subsystem subsystem; };
const Symbol* symbols(std::size_t& count);
const char* subsystem_name(Subsystem value);

} // namespace gtav_recovered

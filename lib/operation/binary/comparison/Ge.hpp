#pragma once

#include "Gt.hpp"
#include "operation/binary/combinator/Swapped.hpp"
#include "operation/binary/logical/Negated.hpp"

using Ge = Negated<Swapped<Gt>>;

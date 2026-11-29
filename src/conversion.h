#pragma once

#include "converter.h"

namespace matconv::detail {

int mdl_to_materialx(const Options &options, bool require_single = false);
int materialx_to_mdl(const Options &options, bool require_single = false);

} // namespace matconv::detail

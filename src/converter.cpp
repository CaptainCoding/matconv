#include "converter.h"

#include <iostream>
#include <stdexcept>

#if MATCONV_WITH_SDK
#include "conversion.h"
#endif

namespace matconv {

#if MATCONV_WITH_SDK
namespace {

bool same_path(const std::filesystem::path &left,
               const std::filesystem::path &right) {
  if (std::filesystem::weakly_canonical(left) ==
      std::filesystem::weakly_canonical(right))
    return true;
  return std::filesystem::exists(left) && std::filesystem::exists(right) &&
         std::filesystem::equivalent(left, right);
}

int mdl_roundtrip(const Options &options) {
  std::filesystem::path intermediate = options.intermediate;
  if (intermediate.empty()) {
    intermediate = options.output;
    intermediate.replace_extension(".mtlx");
    if (std::filesystem::exists(intermediate))
      throw std::runtime_error(
          "The default intermediate file already exists: " +
          intermediate.string() +
          ". Choose another output or explicitly set --intermediate.");
  }
  if (same_path(options.input, options.output) ||
      same_path(options.input, intermediate) ||
      same_path(options.output, intermediate))
    throw std::runtime_error(
        "Input, intermediate and output must be distinct files.");

  Options first = options;
  first.direction = Direction::MdlToMaterialX;
  first.output = intermediate;
  const int result = detail::mdl_to_materialx(first, true);
  if (result != 0)
    return result;

  Options second = options;
  second.direction = Direction::MaterialXToMdl;
  second.input = intermediate;
  second.material.clear();
  second.mdl_paths.clear();
  second.strict = false;
  return detail::materialx_to_mdl(second, true);
}

} // namespace
#endif

int convert(const Options &options) {
#if MATCONV_WITH_SDK
  if (options.direction == Direction::MdlToMaterialX)
    return detail::mdl_to_materialx(options);
  if (options.direction == Direction::MdlRoundtrip)
    return mdl_roundtrip(options);
  return detail::materialx_to_mdl(options);
#else
  (void)options;
  std::cerr << "Conversion requires the MDL SDK and MaterialX MDL generator. "
               "Reconfigure with -DMATCONV_FETCH_DEPENDENCIES=ON.\n";
  return 1;
#endif
}

} // namespace matconv

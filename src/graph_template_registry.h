#pragma once

#include "mdl_translation_utils.h"
#include <functional>
#include <map>
#include <memory>
#include <string>
#include <vector>

namespace matconv::detail::mdl_translation {

// Forward declarations
struct MxExpression;
struct ConversionReport;

/**
 * Graph template for constructing MaterialX subgraphs for MDL functions
 * that don't have direct MaterialX equivalents.
 *
 * Example: math::atan(x) -> atan2(x, 1.0)
 *          math::exp2(x) -> pow(2.0, x)
 */
class GraphTemplate {
public:
  using BuilderFn = std::function<MxExpression(
      const MxExpression &value, mx::NodeGraphPtr graph,
      std::function<std::string(const std::string &)> next_name,
      ConversionReport &report, const std::string &material)>;

  GraphTemplate(const std::string &name, const std::string &description,
                BuilderFn builder)
      : name_(name), description_(description), builder_(builder) {}

  const std::string &name() const { return name_; }
  const std::string &description() const { return description_; }

  MxExpression build(const MxExpression &value, mx::NodeGraphPtr graph,
                     std::function<std::string(const std::string &)> next_name,
                     ConversionReport &report,
                     const std::string &material) const {
    return builder_(value, graph, next_name, report, material);
  }

private:
  std::string name_;
  std::string description_;
  BuilderFn builder_;
};

/**
 * Registry mapping MDL function names (without direct MaterialX equivalent)
 * to their graph templates.
 *
 * Usage:
 *   auto registry = GraphTemplateRegistry::instance();
 *   auto *tmpl = registry.get("math::atan");
 *   if (tmpl) {
 *     result = tmpl->build(input_expr, graph, next_name, report, material);
 *   }
 */
class GraphTemplateRegistry {
public:
  static GraphTemplateRegistry &instance() {
    static GraphTemplateRegistry reg;
    return reg;
  }

  /**
   * Register a template for an MDL function.
   * @param mdl_name Full MDL function name (e.g., "math::atan")
   * @param tmpl Template instance
   */
  void registerTemplate(const std::string &mdl_name,
                        std::shared_ptr<GraphTemplate> tmpl) {
    templates_[mdl_name] = tmpl;
  }

  /**
   * Get a template by MDL function name.
   * @return Pointer to template or nullptr if not registered
   */
  GraphTemplate *get(const std::string &mdl_name) const {
    auto it = templates_.find(mdl_name);
    return it != templates_.end() ? it->second.get() : nullptr;
  }

  /**
   * Check if a template exists for the given MDL function.
   */
  bool has(const std::string &mdl_name) const {
    return templates_.find(mdl_name) != templates_.end();
  }

  /**
   * List all registered template names.
   */
  std::vector<std::string> names() const {
    std::vector<std::string> result;
    for (const auto &pair : templates_) {
      result.push_back(pair.first);
    }
    return result;
  }

  size_t size() const { return templates_.size(); }

private:
  GraphTemplateRegistry();
  ~GraphTemplateRegistry() = default;

  GraphTemplateRegistry(const GraphTemplateRegistry &) = delete;
  GraphTemplateRegistry &operator=(const GraphTemplateRegistry &) = delete;

  std::map<std::string, std::shared_ptr<GraphTemplate>> templates_;
};

} // namespace matconv::detail::mdl_translation

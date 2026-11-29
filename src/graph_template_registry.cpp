#include "graph_template_registry.h"
#include "mdl_translation_utils.h"
#include "materialx_utils.h"

#include <cmath>

namespace matconv::detail::mdl_translation {

namespace {

// Helper to create a constant with appropriate type
MxExpression make_typed_constant(const MxExpression &reference,
                                  const std::string &value,
                                  const std::string &prefix,
                                  mx::NodeGraphPtr graph,
                                  std::function<std::string(const std::string &)> next_name) {
  mx::NodePtr constant = graph->addNode("constant", next_name(prefix), reference.type);
  mx::InputPtr value_input = constant->getInput("value");
  if (value_input) {
    value_input->setValueString(value);
  }
  return {constant, {}, reference.type};
}

// Helper to create unary operation using connect_expression
MxExpression make_unary(const std::string &op, const MxExpression &input,
                        const std::string &prefix, mx::NodeGraphPtr graph,
                        std::function<std::string(const std::string &)> next_name,
                        ConversionReport &report, const std::string &material) {
  mx::NodePtr node = graph->addNode(op, next_name(prefix), input.type);
  mx::InputPtr input_port = node->getInput("in");
  if (!input_port) {
    // Some nodes use different input names
    input_port = node->getInput("in1");
  }
  if (input_port && !connect_expression(input, input_port, report, material, prefix))
    return {};
  return {node, {}, input.type};
}

// Helper to create binary operation
MxExpression make_binary(const std::string &op, const MxExpression &left,
                         const MxExpression &right, const std::string &prefix,
                         mx::NodeGraphPtr graph,
                         std::function<std::string(const std::string &)> next_name,
                         ConversionReport &report, const std::string &material) {
  mx::NodePtr node = graph->addNode(op, next_name(prefix), left.type);
  mx::InputPtr in1 = node->getInput("in1");
  mx::InputPtr in2 = node->getInput("in2");

  if (!in1 || !in2) {
    report.warn(material + ": could not create binary operation: " + op);
    return {};
  }

  if (!connect_expression(left, in1, report, material, prefix + "_left") ||
      !connect_expression(right, in2, report, material, prefix + "_right"))
    return {};

  return {node, {}, left.type};
}

} // namespace

// ==============================================================================
// TEMPLATE BUILDERS
// ==============================================================================

// math::atan(x) -> atan2(x, 1.0)
static MxExpression build_atan(const MxExpression &value, mx::NodeGraphPtr graph,
                                std::function<std::string(const std::string &)> next_name,
                                ConversionReport &report, const std::string &material) {
  if (value.type != "float" && value.type != "vector2" && value.type != "vector3" &&
      value.type != "vector4") {
    report.warn(material + ": math::atan requires a float or float vector.");
    return {};
  }

  MxExpression one = make_typed_constant(value, "1.0", "atan_one", graph, next_name);
  mx::NodePtr atan2_node = graph->addNode("atan2", next_name("atan"), value.type);
  mx::InputPtr in1 = atan2_node->getInput("in1");
  mx::InputPtr in2 = atan2_node->getInput("in2");

  if (!in1 || !in2) {
    report.warn(material + ": could not create atan2 node.");
    return {};
  }

  if (!connect_expression(value, in1, report, material, "atan_input") ||
      !connect_expression(one, in2, report, material, "atan_one")) {
    return {};
  }

  return {atan2_node, {}, value.type};
}

// math::exp2(x) -> pow(2.0, x)
static MxExpression build_exp2(const MxExpression &value, mx::NodeGraphPtr graph,
                                std::function<std::string(const std::string &)> next_name,
                                ConversionReport &report, const std::string &material) {
  MxExpression two = make_typed_constant(value, "2.0", "exp2_base", graph, next_name);
  return make_binary("power", two, value, "exp2", graph, next_name, report, material);
}

// math::log2(x) -> log(x) / log(2.0)
static MxExpression build_log2(const MxExpression &value, mx::NodeGraphPtr graph,
                                std::function<std::string(const std::string &)> next_name,
                                ConversionReport &report, const std::string &material) {
  MxExpression log_x = make_unary("ln", value, "log2_numerator", graph, next_name, report, material);
  if (!log_x.valid()) return {};
  
  MxExpression log_2 = make_typed_constant(value, "2.0", "log2_base", graph, next_name);
  MxExpression log_2_val = make_unary("ln", log_2, "log2_base_log", graph, next_name, report, material);
  if (!log_2_val.valid()) return {};
  
  return make_binary("divide", log_x, log_2_val, "log2", graph, next_name, report, material);
}

// math::log10(x) -> log(x) / log(10.0)
static MxExpression build_log10(const MxExpression &value, mx::NodeGraphPtr graph,
                                 std::function<std::string(const std::string &)> next_name,
                                 ConversionReport &report, const std::string &material) {
  MxExpression log_x = make_unary("ln", value, "log10_numerator", graph, next_name, report, material);
  if (!log_x.valid()) return {};
  
  MxExpression log_10 = make_typed_constant(value, "10.0", "log10_base", graph, next_name);
  MxExpression log_10_val = make_unary("ln", log_10, "log10_base_log", graph, next_name, report, material);
  if (!log_10_val.valid()) return {};
  
  return make_binary("divide", log_x, log_10_val, "log10", graph, next_name, report, material);
}

// math::rsqrt(x) -> 1.0 / sqrt(x)
static MxExpression build_rsqrt(const MxExpression &value, mx::NodeGraphPtr graph,
                                 std::function<std::string(const std::string &)> next_name,
                                 ConversionReport &report, const std::string &material) {
  MxExpression one = make_typed_constant(value, "1.0", "rsqrt_one", graph, next_name);
  MxExpression root = make_unary("sqrt", value, "rsqrt_root", graph, next_name, report, material);
  if (!root.valid()) return {};
  
  return make_binary("divide", one, root, "rsqrt", graph, next_name, report, material);
}

// math::sinh(x) -> (exp(x) - exp(-x)) / 2.0
static MxExpression build_sinh(const MxExpression &value, mx::NodeGraphPtr graph,
                                std::function<std::string(const std::string &)> next_name,
                                ConversionReport &report, const std::string &material) {
  MxExpression exp_x = make_unary("exp", value, "sinh_exp_x", graph, next_name, report, material);
  if (!exp_x.valid()) return {};
  
  MxExpression neg_x = make_unary("negate", value, "sinh_neg_x", graph, next_name, report, material);
  if (!neg_x.valid()) return {};
  
  MxExpression exp_neg_x = make_unary("exp", neg_x, "sinh_exp_neg_x", graph, next_name, report, material);
  if (!exp_neg_x.valid()) return {};
  
  MxExpression diff = make_binary("subtract", exp_x, exp_neg_x, "sinh_diff", graph, next_name, report, material);
  if (!diff.valid()) return {};
  
  MxExpression two = make_typed_constant(value, "2.0", "sinh_divisor", graph, next_name);
  return make_binary("divide", diff, two, "sinh", graph, next_name, report, material);
}

// math::cosh(x) -> (exp(x) + exp(-x)) / 2.0
static MxExpression build_cosh(const MxExpression &value, mx::NodeGraphPtr graph,
                                std::function<std::string(const std::string &)> next_name,
                                ConversionReport &report, const std::string &material) {
  MxExpression exp_x = make_unary("exp", value, "cosh_exp_x", graph, next_name, report, material);
  if (!exp_x.valid()) return {};
  
  MxExpression neg_x = make_unary("negate", value, "cosh_neg_x", graph, next_name, report, material);
  if (!neg_x.valid()) return {};
  
  MxExpression exp_neg_x = make_unary("exp", neg_x, "cosh_exp_neg_x", graph, next_name, report, material);
  if (!exp_neg_x.valid()) return {};
  
  MxExpression sum = make_binary("add", exp_x, exp_neg_x, "cosh_sum", graph, next_name, report, material);
  if (!sum.valid()) return {};
  
  MxExpression two = make_typed_constant(value, "2.0", "cosh_divisor", graph, next_name);
  return make_binary("divide", sum, two, "cosh", graph, next_name, report, material);
}

// math::tanh(x) -> sinh(x) / cosh(x)
static MxExpression build_tanh(const MxExpression &value, mx::NodeGraphPtr graph,
                                std::function<std::string(const std::string &)> next_name,
                                ConversionReport &report, const std::string &material) {
  MxExpression sinh_x = build_sinh(value, graph, next_name, report, material);
  if (!sinh_x.valid()) return {};
  
  MxExpression cosh_x = build_cosh(value, graph, next_name, report, material);
  if (!cosh_x.valid()) return {};
  
  return make_binary("divide", sinh_x, cosh_x, "tanh", graph, next_name, report, material);
}

// math::round_away_from_zero(x)
static MxExpression build_round_away_from_zero(const MxExpression &value, mx::NodeGraphPtr graph,
                                               std::function<std::string(const std::string &)> next_name,
                                               ConversionReport &report, const std::string &material) {
  MxExpression abs_x = make_unary("absval", value, "round_abs", graph, next_name, report, material);
  if (!abs_x.valid()) return {};
  
  MxExpression rounded = make_unary("round", abs_x, "round_val", graph, next_name, report, material);
  if (!rounded.valid()) return {};
  
  MxExpression sign = make_unary("sign", value, "round_sign", graph, next_name, report, material);
  if (!sign.valid()) return {};
  
  return make_binary("multiply", rounded, sign, "round_away", graph, next_name, report, material);
}

// ==============================================================================
// REGISTRY INITIALIZATION
// ==============================================================================

GraphTemplateRegistry::GraphTemplateRegistry() {
  registerTemplate("math::atan", std::make_shared<GraphTemplate>(
                                     "atan", "atan(x) = atan2(x, 1.0)", build_atan));

  registerTemplate("math::exp2", std::make_shared<GraphTemplate>(
                                     "exp2", "exp2(x) = pow(2, x)", build_exp2));

  registerTemplate("math::log2", std::make_shared<GraphTemplate>(
                                     "log2", "log2(x) = log(x) / log(2)", build_log2));

  registerTemplate("math::log10", std::make_shared<GraphTemplate>(
                                      "log10", "log10(x) = log(x) / log(10)", build_log10));

  registerTemplate("math::rsqrt", std::make_shared<GraphTemplate>(
                                      "rsqrt", "rsqrt(x) = 1 / sqrt(x)", build_rsqrt));

  registerTemplate("math::sinh", std::make_shared<GraphTemplate>(
                                     "sinh", "sinh(x) = (exp(x) - exp(-x)) / 2", build_sinh));

  registerTemplate("math::cosh", std::make_shared<GraphTemplate>(
                                     "cosh", "cosh(x) = (exp(x) + exp(-x)) / 2", build_cosh));

  registerTemplate("math::tanh", std::make_shared<GraphTemplate>(
                                     "tanh", "tanh(x) = sinh(x) / cosh(x)", build_tanh));

  registerTemplate(
      "math::round_away_from_zero",
      std::make_shared<GraphTemplate>(
          "round_away_from_zero", "round_away_from_zero(x) = sign(x) * round(abs(x))",
          build_round_away_from_zero));
}

} // namespace matconv::detail::mdl_translation


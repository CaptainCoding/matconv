# Graph Template Registry System

## Overview

The **Graph Template Registry** provides a centralized, structured system for managing MDL→MaterialX composite graph templates. These templates handle MDL functions that have no direct MaterialX equivalent by composing them from simpler MaterialX operations.

**Files:**
- [`src/graph_template_registry.h`](../src/graph_template_registry.h) — Template interface and registry API
- [`src/graph_template_registry.cpp`](../src/graph_template_registry.cpp) — Template implementations and registry initialization

## Motivation

Previously, composite graph construction was **hardcoded** throughout `mdl_expression_translator.cpp`, making it:
- Difficult to audit which functions have implementations
- Hard to extend (duplicated logic, inconsistent patterns)
- Unclear which approximations are used for each function

The registry centralizes all templates into documented, reusable components.

## Architecture

### `GraphTemplate`

A single template for one MDL function. It encapsulates:
- **Name**: Human-readable identifier (e.g., `"atan"`)
- **Description**: Mathematical formula (e.g., `"atan(x) = atan2(x, 1.0)"`)
- **Builder**: Function that constructs the MaterialX subgraph

```cpp
class GraphTemplate {
  using BuilderFn = std::function<MxExpression(
      const MxExpression &value,
      mx::NodeGraphPtr graph,
      std::function<std::string(const std::string &)> next_name,
      ConversionReport &report,
      const std::string &material)>;

  MxExpression build(const MxExpression &value, mx::NodeGraphPtr graph,
                     std::function<std::string(const std::string &)> next_name,
                     ConversionReport &report,
                     const std::string &material) const;
};
```

### `GraphTemplateRegistry`

A singleton registry mapping MDL function names to their templates.

```cpp
class GraphTemplateRegistry {
  static GraphTemplateRegistry &instance();
  void registerTemplate(const std::string &mdl_name, 
                        std::shared_ptr<GraphTemplate> tmpl);
  GraphTemplate *get(const std::string &mdl_name) const;
  bool has(const std::string &mdl_name) const;
  std::vector<std::string> names() const;
  size_t size() const;
};
```

## Registered Templates

| MDL Function | MaterialX Formula | Notes |
|---|---|---|
| `math::atan(x)` | `atan2(x, 1.0)` | Scalar/vector |
| `math::exp2(x)` | `pow(2.0, x)` | - |
| `math::log2(x)` | `log(x) / log(2.0)` | Precision warning |
| `math::log10(x)` | `log(x) / log(10.0)` | Precision warning |
| `math::rsqrt(x)` | `1.0 / sqrt(x)` | Reciprocal square root |
| `math::sinh(x)` | `(exp(x) - exp(-x)) / 2.0` | Overflow warning |
| `math::cosh(x)` | `(exp(x) + exp(-x)) / 2.0` | Overflow warning |
| `math::tanh(x)` | `sinh(x) / cosh(x)` | Composed from sinh/cosh |
| `math::round_away_from_zero(x)` | `sign(x) * round(abs(x))` | Magnitude-based rounding |

## Usage in Translation

### In `mdl_expression_translator.cpp`

When translating an MDL function call without direct MaterialX equivalent:

```cpp
// Before: hardcoded in translate_call()
if (semantic == S::DS_INTRINSIC_MATH_ATAN) {
  // ... complex manual construction ...
  return {node, {}, value.type};
}

// After: use registry
auto &registry = GraphTemplateRegistry::instance();
if (auto *tmpl = registry.get(mdl_name)) {
  return tmpl->build(value, graph_, next_name, report_, material_);
}
```

### Template Builder Pattern

Each builder follows a consistent pattern:

```cpp
static MxExpression build_atan(const MxExpression &value, mx::NodeGraphPtr graph,
                                std::function<std::string(const std::string &)> next_name,
                                ConversionReport &report, const std::string &material) {
  // 1. Validate input type
  if (value.type != "float" && ...) {
    report.warn(...);
    return {};
  }

  // 2. Create intermediate expressions (constants, unary ops, binary ops)
  MxExpression one = make_typed_constant(value, "1.0", "atan_one", graph, next_name);
  mx::NodePtr atan2_node = graph->addNode("atan2", next_name("atan"), value.type);

  // 3. Connect input expressions using connect_expression()
  if (!connect_expression(value, atan2_node->getInput("in1"), report, ...))
    return {};

  // 4. Return the root node
  return {atan2_node, {}, value.type};
}
```

## Helper Functions

### `make_typed_constant()`

Creates a constant node with the appropriate MaterialX type:

```cpp
// Creates a constant node with type matching the input expression
MxExpression one = make_typed_constant(value, "1.0", "my_one", graph, next_name);
```

### `make_unary()`

Wraps a unary operation and handles connection:

```cpp
MxExpression neg = make_unary("negate", value, "negated", graph, next_name, 
                               report, material);
```

### `make_binary()`

Constructs a binary operation with two inputs:

```cpp
MxExpression sum = make_binary("add", left, right, "sum", graph, next_name,
                               report, material);
```

## Extending the Registry

To add a new template for `math::new_function`:

### 1. Define the builder

```cpp
static MxExpression build_new_function(const MxExpression &value, 
                                       mx::NodeGraphPtr graph,
                                       std::function<std::string(const std::string &)> next_name,
                                       ConversionReport &report, 
                                       const std::string &material) {
  // Implementation using make_unary, make_binary, make_typed_constant
  // ...
  return result_expression;
}
```

### 2. Register in `GraphTemplateRegistry::GraphTemplateRegistry()`

```cpp
registerTemplate("math::new_function", 
  std::make_shared<GraphTemplate>(
    "new_function", 
    "new_function(x) = mathematical_description",
    build_new_function));
```

## Compiler Integration

The registry is instantiated as a singleton upon first access:

```cpp
auto &registry = GraphTemplateRegistry::instance();
```

Lazy initialization ensures all templates are built exactly once, regardless of when they're first needed.

## Verification Checklist

When adding or modifying templates:

- [ ] Builder validates input types (scalar vs. vector)
- [ ] All expressions use `connect_expression()` for connections
- [ ] Constant creation uses `make_typed_constant()` for correct types
- [ ] Builder reports warnings for approximations
- [ ] Builder returns empty `MxExpression{}` on error
- [ ] All intermediate nodes increment `report.translated_nodes`
- [ ] Description accurately reflects the mathematical formula
- [ ] No hardcoded names; use `next_name(prefix)` for unique names

## Related Files

- [`src/mdl_translation_utils.h`](../src/mdl_translation_utils.h) — `MxExpression` struct, `connect_expression()`
- [`src/mdl_expression_translator.cpp`](../src/mdl_expression_translator.cpp) — Integration point in `translate_call()`
- [`tests/data/mdl/math_composed.mdl`](../tests/data/mdl/math_composed.mdl) — Test fixtures using composed math

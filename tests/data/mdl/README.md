# MDL converter cases

Each `.mdl` file isolates a conversion feature. `run_mdl_cases.cmake` converts
each case and checks for the expected MaterialX graph rather than a black
BSDF fallback. It also
checks that the reverse MaterialX-to-MDL conversion exports the expected
material. Referenced image assets are copied into a `textures` folder beside
the converted file in either direction, and the generated resource paths are
rebased to that folder. Compatible curve-layer materials use a direct
GGX-over-diffuse closure graph; other cases may use a `standard_surface`
approximation. Conversion warnings identify approximated features;
`mtlx-to-mdl` continues to use MaterialX's MDL shader generator for the
reverse direction.

| File | Focus |
|---|---|
| `diffuse_matte.mdl` | diffuse color and roughness |
| `ggx_reflect.mdl` | GGX reflection |
| `ggx_anisotropic.mdl` | Parameterized GGX roughness with the U axis rougher |
| `ggx_anisotropic_swapped.mdl` | Parameterized GGX roughness with the V axis rougher |
| `ggx_anisotropic_zero.mdl` | Zero roughness on both parameterized axes |
| `ggx_anisotropic_conductor.mdl` | Anisotropic GGX beneath conductor Fresnel |
| `ggx_layer_isotropic.mdl` | Isotropic upper layer after an anisotropic base |
| `ggx_layer_anisotropic.mdl` | Weighted anisotropic layers with different tangents |
| `colored_ggx_layers.mdl` | Color custom curve over weighted isotropic and anisotropic GGX layers |
| `ggx_transmit.mdl` | Smooth GGX transmission with material IOR 1.6 |
| `ggx_transmit_rough.mdl` | Rough, tinted GGX transmission with material IOR 1.6 |
| `ggx_glass_smooth.mdl` | Smooth combined GGX reflection and transmission |
| `ggx_glass_rough.mdl` | Rough, tinted combined GGX reflection and transmission |
| `ggx_multiscatter.mdl` | GGX reflection with multiscatter tint |
| `conditional_bsdf.mdl` | Parameter-driven BSDF branches and scalar Abbe IOR |
| `specular_coat.mdl` | Specular reflection layer over transmissive GGX |
| `fresnel_glass.mdl` | Thin-walled Fresnel reflection and transmission |
| `simple_glossy_glass.mdl` | Phong glossy Fresnel glass with distinct reflection and transmission roughness |
| `simple_glossy_reflect.mdl` | Anisotropic Phong glossy reflection |
| `separate_tint_glass.mdl` | Separate reflection and transmission tint across a weighted BSDF layer |
| `curve_reflection.mdl` | Custom-curve reflection over an empty base |
| `curve_film_zero.mdl` | Custom-curve reflection with a zero-thickness thin film |
| `weighted_layer.mdl` | weighted BSDF layering |
| `weighted_thin_film.mdl` | Outer weight around a thin-film subtree |
| `weighted_conductor.mdl` | Outer weight around a conductor subtree |
| `weighted_nested.mdl` | Outer weight around a nested layer |
| `parameterized_scatter_mode.mdl` | Enum scatter-mode default and loss warning |
| `parameterized_scatter_both.mdl` | Parameterized reflection and transmission default |
| `directional_glass.mdl` | Preservation of transmission under an omitted directional factor |
| `measured_curve_glass.mdl` | Preservation of transmission under an omitted measured factor |
| `custom_curve_layer.mdl` | Fresnel-shaped BSDF layering |
| `direct_curve_cases.mdl` | Parameterized anisotropic direct layer and conservative fallback cases |
| `thin_film.mdl` | thin-film parameters |
| `emission.mdl` | surface emission |
| `color_lerp.mdl` | componentwise color interpolation |
| `textured_diffuse.mdl` | UV0 image lookup using `textures/checker.png` |
| `textured_roughness.mdl` | UV0 image-driven GGX roughness |
| `base_file_texture.mdl` | `base::file_texture` color and average mono with scale and offset |
| `base_file_texture_alpha.mdl` | Alpha, luminance and maximum mono outputs with scale and offset |
| `base_file_texture_transformed.mdl` | Identity texture-coordinate matrix |
| `base_checker.mdl` | 3D checker color, blurred edges and luminance mono |
| `texture_return_conditional.mdl` | Nested texture-return choices preserve color and mono branches |
| `texture_return_partial.mdl` | Conditional alpha-mono branch and warning for an unsupported branch |
| `texture_function.mdl` | Nested texture functions with bound images and distinct transformed UVs |
| `texture_function_unsupported.mdl` | Unsupported texture-function statement body reports a loss |
| `struct_fields.mdl` | Conditional user-defined struct fields retain parameters |
| `struct_fields_partial.mdl` | An unsupported struct-field branch is not substituted silently |
| `texture_channels.mdl` | Texture channel indexing, numeric selection and negation |
| `metallic_diffuse_layer.mdl` | Color-weighted metallic and diffuse layering approximation |
| `color_layers.mdl` | Layer blend/add/multiply/overlay/screen, boolean expressions and signed scalar remainder |
| `matrix2.mdl` | Parameterized 2×2 matrix products, vector multiplication and column indexing |
| `fractional_color.mdl` | Fractional part of a vector, including a negative coordinate |
| `scalar_vector_constructor.mdl` | Scalar replication and lengths for two-, three- and four-component vectors |
| `vector_lerp.mdl` | Componentwise vector interpolation with independently varying weights |
| `perlin_texture.mdl` | Object-space 3D noise with octave accumulation and color thresholds |
| `perlin_unsupported.mdl` | Warning and omission for unsupported Perlin phase |
| `radians_vector.mdl` | Vector-valued degrees-to-radians conversion |
| `math_extended.mdl` | Inverse trigonometry, distance, degrees and inequality |
| `math_composed.mdl` | Composed graphs for inverse tangent, powers/logarithms, reciprocal root, hyperbolic functions, step, finite checks, rounding, array results, reductions and blackbody |
| `microfacet_variants.mdl` | Beckmann and GGX V-cavities glossy approximations |
| `sheen_fabric.mdl` | Sheen reflection with a diffuse multiscatter BSDF |
| `unsupported_color_layer.mdl` | Unsupported mode warning and propagation of failed expressions |
| `uv_transform.mdl` | Parameterized scale, translation and matrix-product rotation |
| `uv_function.mdl` | Nested expression-bodied UV functions with parameters and normal-map tangents |
| `uv_function_conditional.mdl` | Conditional UV coordinates and normal-map tangents |
| `uv_function_statement.mdl` | Local statements, conditional UVs and tangent selection with independent texture lookups |
| `uv_function_statement_matrix.mdl` | Matrix-product UVs and normal-map tangents in a function with local statements |
| `uv_function_statement_partial.mdl` | Unsupported inlined UV branch reports the UV0 fallback |
| `uv_function_unsupported.mdl` | Warning and UV0 fallback when the SDK cannot inline control flow |
| `unsupported_uv.mdl` | Explicit UV0 fallback for spherical projection |
| `normal_layer.mdl` | Tangent-space normal texture on a BSDF layer |
| `normal_layer_uv.mdl` | Rotated and scaled UV coordinates with a normal texture |
| `normal_geometry.mdl` | Rotated normal texture on geometry, including tangent flip |
| `geometry_normal_coat.mdl` | Geometry normal on the surface, coat and backface |
| `geometry_normal_layer.mdl` | Independent layer normal retained with a combination warning |

Configure with the `mdl-with-image-plugin` preset so the MDL SDK can resolve
the image resource. The conversion tests check document contents and resource
packaging; they do not render or establish visual equivalence.

The MDL SDK's `df_native` example currently returns zero for 3D texture lookups.
GGX multiscatter uses 3D BSDF tables, so the example can render valid materials
white or black, particularly generated materials in class-compilation mode.
Local diagnostic renders with a 3D BSDF-table lookup no longer exhibited these
failures in the reflection, glass, diffuse and texture cases tested. This does
not establish equivalence for all materials or renderer configurations.

The optional adapted renderer requires Clang 12 for the SDK's LLVM 12
bitcode. Configure a fresh build with
`cmake --preset mdl-diagnostic-renderer -Dclang_PATH=<path-to-clang-12>`, then
`cmake --build build/mdl-diagnostic-renderer --target examples-mdl_core-df_native matconv_diagnostic_texture_test`.
Run its image tests with
`ctest --test-dir build/mdl-diagnostic-renderer -R '^matconv_diagnostic_texture$' --output-on-failure`.
The renderer handles BSDF tables but not general 3D textures or volume effects.

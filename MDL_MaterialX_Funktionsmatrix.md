# MDL → MaterialX: Funktions- und Operatorenmatrix

Stand: 24.11.2026. Statischer Abgleich des aktuellen Arbeitsbaums; keine neue Prüfung aller Überladungen oder Renderer.

Die Liste umfasst **alle 232 echten Semantikklassen** des eingebundenen MDL SDK und **alle 36 exportierten Funktionen von `::base`**. Überladungen einer Funktion sind jeweils zusammengefasst. Marker `FIRST`/`LAST` sind keine Funktionen. Beliebige eigene Module, NVIDIA-Zusatzmodule und externe Bibliotheken sind nicht vollständig aufzählbar und hier nicht erfasst. Annotationsmodule sind Metadaten, keine Shaderfunktionen, und ebenfalls nicht enthalten.

**Teilweise / Näherung** heißt: mindestens ein aktiver Pfad existiert; nicht alle Typen, Parameter, Kombinationen oder Backends sind garantiert. **Nicht eigens umgesetzt** heißt: kein eigener allgemeiner Handler für die angegebene Operation; SDK-Konstantenfaltung oder Expansion eines einfachen Funktionskörpers kann einzelne Fälle trotzdem übersetzen. **Kein Shading-Knoten** kennzeichnet Debug-Funktionen. Ein `—` bedeutet nicht, dass MaterialX prinzipiell keinen möglichen Knoten besitzt, sondern dass keine entsprechende aktive Zuordnung belegt ist. Mit **Kandidat** gekennzeichnete MaterialX-Knoten existieren, sind aber für diesen MDL-Fall nicht implementiert und nicht als äquivalent geprüft. Der SDK-Name ist die eindeutige Semantikklasse, nicht zwingend der MDL-Funktionsname.

**Inventar:** 109 Funktionen teilweise/näherungsweise, 156 ohne eigenen allgemeinen Handler, 3 Debug-Funktionen. Das sind keine Erfolgsquoten für Überladungen oder Materialien.

Direkter Closure-Pfad: `df::custom_curve_layer` mit reflektierendem GGX (`tint = color(1)`, kein Backscatter) über diffuser Basis ohne Diffus-Multiscatter, nichtemittierend und mit IOR 1; nur bei übersetzbaren Eingängen. MaterialX-GGX-Energiekompensation kann von MDL abweichen. Andere BSDF-Kombinationen verwenden den `standard_surface`-Näherungspfad oder eine ausdrücklich gemeldete Auslassung.

Quellen: [SDK-Semantikliste](build/mdl-with-image-plugin/_deps/matconv_mdl_sdk-src/include/mi/neuraylib/ifunction_definition.h), [SDK-base.mdl](build/mdl-with-image-plugin/_deps/matconv_mdl_sdk-src/src/shaders/mdl/base/base.mdl), [Ausdrucksübersetzung](src/mdl_expression_translator.cpp), [Mathematik](src/mdl_translation_utils.cpp), [Texturen](src/mdl_texture_translation.cpp), [BSDF-Fallback](src/mdl_bsdf_translation.cpp), [direkter Closure-Pfad](src/mdl_native_bsdf_translation.cpp), [Materialpfad](src/mdl_to_materialx.cpp), [Fixtures](tests/data/mdl/README.md).

## Umgesetzt: teilweise oder näherungsweise

### Operatoren und Konstruktoren

| MDL-Funktion / Operator | MaterialX-Funktion / Graph | Status und Einschränkung | SDK-Semantik |
|---|---|---|---|
| `Benutzer-/Bibliotheksfunktion` | Expansion des Ausdruckskörpers | Ausdruckskörper und Argumente werden, soweit verfügbar und übersetzbar, expandiert; keine allgemeine AST-Brücke. | `DS_UNKNOWN` |
| `Typkonvertierender Konstruktor` | convert; combine2/3/4 | Spezielle color/float3-Konvertierung und color/float2/3/4 aus float; keine allgemeine Konvertierung. | `DS_CONV_CONSTRUCTOR` |
| `Vektor-/Farbkonstruktor` | combine2/3/4 | combine2/3/4 für ausgewählte float-Vektoren und color; Strukturfelder gesondert behandelt. | `DS_ELEM_CONSTRUCTOR` |
| `Leere DF-Referenz` | standard_surface (leere Loben) | Ein bereits vom SDK erzeugter ungültiger DF-Konstantenwert wird als leerer BSDF behandelt; kein allgemeiner Konstruktor-Handler. | `DS_INVALID_REF_CONSTRUCTOR` |
| `! (logisch)` | not | not für bool. | `DS_LOGICAL_NOT` |
| `- (unär)` | subtract | 0 minus Wert für float und float2/3/4; andere Typen nicht direkt. | `DS_NEGATIVE` |
| `[] (Index)` | extract; float4x4-Sonderpfad | extract bei konstantem float-Vektorindex; Sonderweg für konstante Spaltenindizes von float4x4; kein allgemeiner Arrayzugriff. | `DS_ARRAY_INDEX` |
| `*` | multiply; float4x4-Sonderpfad | multiply; float4x4 × float4 zusätzlich spezieller expandierter Pfad. | `DS_MULTIPLY` |
| `/` | divide | divide; abhängig von Typ und NodeDef. | `DS_DIVIDE` |
| `+` | add | add; abhängig von Typ und NodeDef. | `DS_PLUS` |
| `-` | subtract | subtract; abhängig von Typ und NodeDef. | `DS_MINUS` |
| `<` | ifgreater | ifgreater mit vertauschten Operanden; float/int. | `DS_LESS` |
| `<=` | ifgreatereq | ifgreatereq mit vertauschten Operanden; float/int. | `DS_LESS_OR_EQUAL` |
| `>=` | ifgreatereq | ifgreatereq; float/int. | `DS_GREATER_OR_EQUAL` |
| `>` | ifgreater | ifgreater; float/int. | `DS_GREATER` |
| `==` | ifequal | ifequal; float/int/bool. | `DS_EQUAL` |
| `!=` | ifequal + not | ifequal + not; float/int/bool. | `DS_NOT_EQUAL` |
| `&&` | and | and für bool. | `DS_LOGICAL_AND` |
| `logisch oder` | or | or für bool. | `DS_LOGICAL_OR` |
| `?: (bedingter Ausdruck)` | ifequal; BSDF-Parameter-Näherung | Bedingte Wertauswahl; BSDFs separat approximiert. Struct-Felder und strikte UV-Pfade verlangen beide Zweige; sonst kann ein einzelner erfolgreicher Zweig mit Warnung beide ersetzen. | `DS_TERNARY` |

### Mathematik

| MDL-Funktion / Operator | MaterialX-Funktion / Graph | Status und Einschränkung | SDK-Semantik |
|---|---|---|---|
| `math::abs` | absval | MaterialX `absval`; nur unterstützte Typ-/Argumentkombinationen, Backend und Sonderfälle prüfen. | `DS_INTRINSIC_MATH_ABS` |
| `math::acos` | acos | MaterialX acos; unterstützte Typ-/Argumentkombinationen. | `DS_INTRINSIC_MATH_ACOS` |
| `math::all` / `math::any` | boolescher Durchgriff | Für die skalare `bool`-Überladung identischer Durchgriff; bool2/3/4 haben in den eingebundenen MaterialX-Bibliotheken keinen passenden bool-Vektortyp. | `DS_INTRINSIC_MATH_ALL` / `DS_INTRINSIC_MATH_ANY` |
| `math::asin` | asin | MaterialX asin; unterstützte Typ-/Argumentkombinationen. | `DS_INTRINSIC_MATH_ASIN` |
| `math::atan` | atan2(a, 1) | Graph aus atan2 und typgleichem Eins-Vektor; float und float2/3/4. | `DS_INTRINSIC_MATH_ATAN` |
| `math::atan2` | atan2 | MaterialX atan2; unterstützte Typ-/Argumentkombinationen. | `DS_INTRINSIC_MATH_ATAN2` |
| `math::average` | dotproduct | MaterialX `dotproduct`; nur unterstützte Typ-/Argumentkombinationen, Backend und Sonderfälle prüfen. | `DS_INTRINSIC_MATH_AVERAGE` |
| `math::ceil` | ceil | MaterialX `ceil`; nur unterstützte Typ-/Argumentkombinationen, Backend und Sonderfälle prüfen. | `DS_INTRINSIC_MATH_CEIL` |
| `math::clamp` | clamp | MaterialX `clamp`; nur unterstützte Typ-/Argumentkombinationen, Backend und Sonderfälle prüfen. | `DS_INTRINSIC_MATH_CLAMP` |
| `math::cos` | cos | MaterialX `cos`; nur unterstützte Typ-/Argumentkombinationen, Backend und Sonderfälle prüfen. | `DS_INTRINSIC_MATH_COS` |
| `math::cross` | crossproduct | MaterialX `crossproduct`; nur unterstützte Typ-/Argumentkombinationen, Backend und Sonderfälle prüfen. | `DS_INTRINSIC_MATH_CROSS` |
| `math::degrees` | multiply | Multiplikation mit 180/π; float und float2/3/4. | `DS_INTRINSIC_MATH_DEGREES` |
| `math::distance` | distance; skalar: subtract + absval | Vektoren mit distance, skalar als abs(a-b). | `DS_INTRINSIC_MATH_DISTANCE` |
| `math::dot` | dotproduct | MaterialX `dotproduct`; nur unterstützte Typ-/Argumentkombinationen, Backend und Sonderfälle prüfen. | `DS_INTRINSIC_MATH_DOT` |
| `math::exp` | exp | MaterialX `exp`; nur unterstützte Typ-/Argumentkombinationen, Backend und Sonderfälle prüfen. | `DS_INTRINSIC_MATH_EXP` |
| `math::exp2` | power(2, a) | Graph aus MaterialX `power` und typgleicher Basis 2; float, float2/3/4 und color. | `DS_INTRINSIC_MATH_EXP2` |
| `math::floor` | floor | MaterialX `floor`; nur unterstützte Typ-/Argumentkombinationen, Backend und Sonderfälle prüfen. | `DS_INTRINSIC_MATH_FLOOR` |
| `math::fmod` | divide + absval + sign + floor + multiply + subtract | Aus divide/absval/floor/sign/multiply/subtract aufgebaut; nur float, Randfälle prüfen. | `DS_INTRINSIC_MATH_FMOD` |
| `math::frac` | fract | MaterialX `fract`; nur unterstützte Typ-/Argumentkombinationen, Backend und Sonderfälle prüfen. | `DS_INTRINSIC_MATH_FRAC` |
| `math::length` | magnitude | MaterialX `magnitude`; nur unterstützte Typ-/Argumentkombinationen, Backend und Sonderfälle prüfen. | `DS_INTRINSIC_MATH_LENGTH` |
| `math::lerp` | mix; color: add + subtract + multiply | MaterialX `mix`; nur unterstützte Typ-/Argumentkombinationen, Backend und Sonderfälle prüfen. | `DS_INTRINSIC_MATH_LERP` |
| `math::log` | ln | MaterialX `ln`; nur unterstützte Typ-/Argumentkombinationen, Backend und Sonderfälle prüfen. | `DS_INTRINSIC_MATH_LOG` |
| `math::log2` / `math::log10` | ln × 1/ln(2) bzw. ln × 1/ln(10) | Zusammengesetzter Graph; float, float2/3/4 und color. Wertebereichs- und Backendverhalten prüfen. | `DS_INTRINSIC_MATH_LOG2` / `DS_INTRINSIC_MATH_LOG10` |
| `math::luminance` | dotproduct | dotproduct mit MDL-Luminanzkoeffizienten. | `DS_INTRINSIC_MATH_LUMINANCE` |
| `math::max` | max | MaterialX `max`; nur unterstützte Typ-/Argumentkombinationen, Backend und Sonderfälle prüfen. | `DS_INTRINSIC_MATH_MAX` |
| `math::max_value` / `math::min_value` | extract + max/min | Float-Vektoren und color werden komponentenweise zerlegt und reduziert; Skalare werden durchgereicht. Double-Typen sind nicht unterstützt. | `DS_INTRINSIC_MATH_MAX_VALUE` / `DS_INTRINSIC_MATH_MIN_VALUE` |
| `math::min` | min | MaterialX `min`; nur unterstützte Typ-/Argumentkombinationen, Backend und Sonderfälle prüfen. | `DS_INTRINSIC_MATH_MIN` |
| `math::normalize` | normalize | MaterialX `normalize`; nur unterstützte Typ-/Argumentkombinationen, Backend und Sonderfälle prüfen. | `DS_INTRINSIC_MATH_NORMALIZE` |
| `math::pow` | power | MaterialX `power`; nur unterstützte Typ-/Argumentkombinationen, Backend und Sonderfälle prüfen. | `DS_INTRINSIC_MATH_POW` |
| `math::rsqrt` | 1 / sqrt(a) | Zusammengesetzter Graph; unterstützte float-/Vektor-/Farbtypen. Null- und negative Eingaben gemäß Backend prüfen. | `DS_INTRINSIC_MATH_RSQRT` |
| `math::radians` | multiply | Multiplikation mit π/180; float und float2/3/4. | `DS_INTRINSIC_MATH_RADIANS` |
| `math::round` | round | MaterialX `round`; nur unterstützte Typ-/Argumentkombinationen, Backend und Sonderfälle prüfen. | `DS_INTRINSIC_MATH_ROUND` |
| `math::round_away_from_zero` | sign(a) × floor(abs(a) + 0.5) | Kompositionsgraph für float und float2/3/4; Rundung exakt bei Halbwerten prüfen. | `DS_INTRINSIC_MATH_ROUND_AWAY_FROM_ZERO` |
| `math::saturate` | clamp | MaterialX `clamp`; nur unterstützte Typ-/Argumentkombinationen, Backend und Sonderfälle prüfen. | `DS_INTRINSIC_MATH_SATURATE` |
| `math::sincos` | sin oder cos | Konstanter Arrayindex 0 → sin, 1 → cos; ein vollständiger MDL-Arraywert wird nicht ausgegeben. | `DS_INTRINSIC_MATH_SINCOS` |
| `math::modf` | absval + floor + sign + multiply + subtract | Konstanter Arrayindex 0 → vorzeichenbehafteter Bruchteil, 1 → Ganzzahlteil; float und float2/3/4. | `DS_INTRINSIC_MATH_MODF` |
| `math::sign` | sign | MaterialX `sign`; nur unterstützte Typ-/Argumentkombinationen, Backend und Sonderfälle prüfen. | `DS_INTRINSIC_MATH_SIGN` |
| `math::sin` | sin | MaterialX `sin`; nur unterstützte Typ-/Argumentkombinationen, Backend und Sonderfälle prüfen. | `DS_INTRINSIC_MATH_SIN` |
| `math::sinh` / `math::cosh` | (exp(a) ∓ exp(-a)) × 0.5 | Graph-Komposition für float und float2/3/4; mögliche Unterschiede durch Überlauf. | `DS_INTRINSIC_MATH_SINH` / `DS_INTRINSIC_MATH_COSH` |
| `math::smoothstep` | smoothstep | MaterialX `smoothstep`; nur unterstützte Typ-/Argumentkombinationen, Backend und Sonderfälle prüfen. | `DS_INTRINSIC_MATH_SMOOTHSTEP` |
| `math::sqrt` | sqrt; color: power | MaterialX `sqrt`; nur unterstützte Typ-/Argumentkombinationen, Backend und Sonderfälle prüfen. | `DS_INTRINSIC_MATH_SQRT` |
| `math::tan` | tan | MaterialX `tan`; nur unterstützte Typ-/Argumentkombinationen, Backend und Sonderfälle prüfen. | `DS_INTRINSIC_MATH_TAN` |
| `math::tanh` | sign(a) × (1 − exp(−2|a|)) / (1 + exp(−2|a|)) | Stabilere Graph-Komposition für float und float2/3/4; Rundung und Extremwerte bleiben backendabhängig. | `DS_INTRINSIC_MATH_TANH` |
| `math::step` | ifgreatereq + 0/1; Vektor: extract + combine | MDL `step(edge, x)` als Auswahl für float und float2/3/4. | `DS_INTRINSIC_MATH_STEP` |
| `math::isnan` | not(ifequal(a, a)) | Skalar-float; NaN-Vergleichssemantik des Renderers beachten. | `DS_INTRINSIC_MATH_ISNAN` |
| `math::isfinite` | ifgreatereq(MAX, a) and ifgreatereq(a, −MAX) | Skalar-float; finite range wird gegen größte darstellbare float-Grenzen geprüft. | `DS_INTRINSIC_MATH_ISFINITE` |
| `math::blackbody` | blackbody | MaterialX-pbrlib-Knoten; ausgegebene Farbwerte können implementationsabhängig abweichen. | `DS_INTRINSIC_MATH_BLACKBODY` |

### Zustand

| MDL-Funktion / Operator | MaterialX-Funktion / Graph | Status und Einschränkung | SDK-Semantik |
|---|---|---|---|
| `state::normal` | normal | normal im World-Space; Raumkonvention prüfen. | `DS_INTRINSIC_STATE_NORMAL` |
| `state::texture_coordinate` | texcoord | texcoord; UV-Set und Koordinatenpfad beachten. | `DS_INTRINSIC_STATE_TEXTURE_COORDINATE` |
| `state::texture_tangent_u` | tangent | tangent mit Index, World-Space. | `DS_INTRINSIC_STATE_TEXTURE_TANGENT_U` |
| `state::texture_tangent_v` | bitangent | bitangent mit Index, World-Space. | `DS_INTRINSIC_STATE_TEXTURE_TANGENT_V` |

### Textur

| MDL-Funktion / Operator | MaterialX-Funktion / Graph | Status und Einschränkung | SDK-Semantik |
|---|---|---|---|
| `tex::lookup_float` | image | image nur 2D und konstante Ressource; UV, Wrap, Gamma und weitere Lookup-Parameter nur eingeschränkt. | `DS_INTRINSIC_TEX_LOOKUP_FLOAT` |
| `tex::lookup_float2` | image | image nur 2D und konstante Ressource; UV, Wrap, Gamma und weitere Lookup-Parameter nur eingeschränkt. | `DS_INTRINSIC_TEX_LOOKUP_FLOAT2` |
| `tex::lookup_float3` | image | image nur 2D und konstante Ressource; UV, Wrap, Gamma und weitere Lookup-Parameter nur eingeschränkt. | `DS_INTRINSIC_TEX_LOOKUP_FLOAT3` |
| `tex::lookup_float4` | image | image nur 2D und konstante Ressource; UV, Wrap, Gamma und weitere Lookup-Parameter nur eingeschränkt. | `DS_INTRINSIC_TEX_LOOKUP_FLOAT4` |
| `tex::lookup_color` | image | image nur 2D und konstante Ressource; UV, Wrap, Gamma und weitere Lookup-Parameter nur eingeschränkt. | `DS_INTRINSIC_TEX_LOOKUP_COLOR` |

### BSDF / EDF / VDF

| MDL-Funktion / Operator | MaterialX-Funktion / Graph | Status und Einschränkung | SDK-Semantik |
|---|---|---|---|
| `df::diffuse_reflection_bsdf` | standard_surface; direkt: oren_nayar_diffuse_bsdf | Direkter Closure nur als diffuse Basis des unterstützten custom_curve_layer; sonst Näherung. | `DS_INTRINSIC_DF_DIFFUSE_REFLECTION_BSDF` |
| `df::specular_bsdf` | standard_surface | Glattes Specular bzw. Coat-Näherung. | `DS_INTRINSIC_DF_SPECULAR_BSDF` |
| `df::simple_glossy_bsdf` | standard_surface | Phong wird als GGX angenähert. | `DS_INTRINSIC_DF_SIMPLE_GLOSSY_BSDF` |
| `df::diffuse_edf` | standard_surface.emission | Intensität angenähert; EDF-Verteilung nicht allgemein übersetzt. | `DS_INTRINSIC_DF_DIFFUSE_EDF` |
| `df::weighted_layer` | standard_surface | Nur bestimmte Schichten; keine allgemeine Closure-Abbildung. | `DS_INTRINSIC_DF_WEIGHTED_LAYER` |
| `df::fresnel_layer` | standard_surface | Näherung, abhängig von den beteiligten Schichten. | `DS_INTRINSIC_DF_FRESNEL_LAYER` |
| `df::custom_curve_layer` | layer + generalized_schlick_bsdf + oren_nayar_diffuse_bsdf; sonst standard_surface | Direkt nur reflektierendes weißes GGX über diffuser Basis, weitere Bedingungen siehe Einleitung; Multiscatter kann abweichen. | `DS_INTRINSIC_DF_CUSTOM_CURVE_LAYER` |
| `df::thin_film` | standard_surface.thin_film_thickness + thin_film_IOR | Nur unterstützte Schichten; farbiger IOR wird skalarisiert. | `DS_INTRINSIC_DF_THIN_FILM` |
| `df::tint` | multiply + standard_surface | Reflexions-/Transmissionstint nur für kompatible Basen. | `DS_INTRINSIC_DF_TINT` |
| `df::microfacet_beckmann_smith_bsdf` | standard_surface | GGX statt Beckmann-Smith; explizite Näherung. | `DS_INTRINSIC_DF_MICROFACET_BECKMANN_SMITH_BSDF` |
| `df::microfacet_ggx_smith_bsdf` | generalized_schlick_bsdf; sonst standard_surface | Direkt nur im unterstützten custom_curve_layer; sonst GGX-Näherung. | `DS_INTRINSIC_DF_MICROFACET_GGX_SMITH_BSDF` |
| `df::microfacet_beckmann_vcavities_bsdf` | standard_surface | GGX statt Beckmann V-Cavities; explizite Näherung. | `DS_INTRINSIC_DF_MICROFACET_BECKMANN_VCAVITIES_BSDF` |
| `df::microfacet_ggx_vcavities_bsdf` | standard_surface | GGX-Smith statt V-Cavities; explizite Näherung. | `DS_INTRINSIC_DF_MICROFACET_GGX_VCAVITIES_BSDF` |
| `df::color_custom_curve_layer` | standard_surface | Sonderfälle; farbige Kurve nicht allgemein erhalten. | `DS_INTRINSIC_DF_COLOR_CUSTOM_CURVE_LAYER` |
| `df::fresnel_factor` | standard_surface | Leiter-Näherung, nicht für beliebige Basen. | `DS_INTRINSIC_DF_FRESNEL_FACTOR` |
| `df::sheen_bsdf` | standard_surface.sheen | Sheen-Näherung, nicht sämtliche Parameter/Schichten. | `DS_INTRINSIC_DF_SHEEN_BSDF` |

### SDK-DAG

| MDL-Funktion / Operator | MaterialX-Funktion / Graph | Status und Einschränkung | SDK-Semantik |
|---|---|---|---|
| `Struct-Feldzugriff` | Feldweise Ausdrücke; ifequal | Spezielle texture_coordinate_info-/texture_return-Felder und allgemeine Struct-Felder aus erreichbaren Ausdruckskörpern/Konstruktoren/Konstanten/ternären Zweigen. | `DS_INTRINSIC_DAG_FIELD_ACCESS` |
| `Arraykonstruktor` | blend_color_layers-Sonderpfad | Kein allgemeiner Arraywert; spezieller Konstruktor wird bei blend_color_layers ausgelesen. | `DS_INTRINSIC_DAG_ARRAY_CONSTRUCTOR` |

### base

| MDL-Funktion / Operator | MaterialX-Funktion / Graph | Status und Einschränkung | SDK-Semantik |
|---|---|---|---|
| `base::coordinate_source` | texcoord; position; tangent/bitangent | Rückgabe texture_coordinate_info. UVW-, Objekt- und Weltkoordinaten im speziellen UV-/Tangentenpfad. | — |
| `base::transform_coordinate` | combine3 + extract + multiply + add; Tangenten-Graph | Rückgabe texture_coordinate_info. Begrenzte Matrix- und Koordinatenfälle. | — |
| `base::file_texture` | image + multiply + add; extract / dotproduct / max | Rückgabe texture_return. 2D mit konstanter Ressource; tint und mono_average/alpha/luminance/maximum; Crop, Clip, Animation und UV können abweichen. | — |
| `base::abbe_number_ior` | IOR-Eingang | Rückgabe color. IOR erhalten, Abbe-Dispersion ausgelassen. | — |
| `base::tangent_space_normal_texture` | image + normalmap + tangent/bitangent | Rückgabe float3. Normalmap-Näherung; Crop, Clip, Wrap und Tangentenbasis können abweichen. | — |
| `base::blend_color_layers` | mix + add + multiply + ifgreater | Rückgabe texture_return. Nur bestimmte Blendmodi und explizite Arrays; mono nur average. | — |
| `base::checker_texture` | fract + floor + mix + arithmetischer Graph | Rückgabe texture_return. 3D-Checker mit Position, Blur, tint und luminance mono; kein Baking. | — |
| `base::perlin_noise_texture` | noise3d + mix + arithmetischer Graph | Rückgabe texture_return. Näherung: MaterialX-3D- statt MDL-4D-Noise; nur tint und begrenzte konstante Parameter. | — |
| `base::architectural_gloss_to_rough` | sqrt + exp2 + ifgreatereq | Ausdruckskörper zu einem MaterialX-Graph expandiert; MDL-Parameterbereich und Endpunkt beachten. | — |
| `base::gloss_to_rough` | subtract | Ausdruckskörper expandiert; einfache Invertierung, Range-Metadaten werden nicht übernommen. | — |
| `base::blackbody_emission` | clamp + mix + blackbody | Ausdruckskörper expandiert; Farbwerte folgen dem MaterialX-blackbody-Implementierungspfad. | — |

## Noch nicht eigens umgesetzt

### Operatoren und Konstruktoren

| MDL-Funktion / Operator | MaterialX-Funktion / Graph | Status und Einschränkung | SDK-Semantik |
|---|---|---|---|
| `DS_COLOR_SPECTRUM_CONSTRUCTOR` | — | Kein eigener allgemeiner dynamischer Dispatch; ggf. bereits vom SDK gefaltet/gesenkt. | `DS_COLOR_SPECTRUM_CONSTRUCTOR` |
| `DS_MATRIX_ELEM_CONSTRUCTOR` | — | Kein eigener allgemeiner dynamischer Dispatch; ggf. bereits vom SDK gefaltet/gesenkt. | `DS_MATRIX_ELEM_CONSTRUCTOR` |
| `DS_MATRIX_DIAG_CONSTRUCTOR` | — | Kein eigener allgemeiner dynamischer Dispatch; ggf. bereits vom SDK gefaltet/gesenkt. | `DS_MATRIX_DIAG_CONSTRUCTOR` |
| `DS_DEFAULT_STRUCT_CONSTRUCTOR` | — | Kein eigener allgemeiner Handler; SDK-Faltung oder Ausdrucksexpansion im Einzelfall möglich. | `DS_DEFAULT_STRUCT_CONSTRUCTOR` |
| `DS_TEXTURE_CONSTRUCTOR` | — | Kein eigener allgemeiner dynamischer Dispatch; ggf. bereits vom SDK gefaltet/gesenkt. | `DS_TEXTURE_CONSTRUCTOR` |
| `DS_CONV_OPERATOR` | — | Kein eigener allgemeiner dynamischer Dispatch; ggf. bereits vom SDK gefaltet/gesenkt. | `DS_CONV_OPERATOR` |
| `DS_COPY_CONSTRUCTOR` | — | Kein eigener allgemeiner dynamischer Dispatch; ggf. bereits vom SDK gefaltet/gesenkt. | `DS_COPY_CONSTRUCTOR` |
| `~` | — | Kein eigener allgemeiner dynamischer Dispatch; ggf. bereits vom SDK gefaltet/gesenkt. | `DS_BITWISE_COMPLEMENT` |
| `+ (unär)` | — | Kein eigener allgemeiner dynamischer Dispatch; ggf. bereits vom SDK gefaltet/gesenkt. | `DS_POSITIVE` |
| `++x` | — | Kein eigener allgemeiner Handler; SDK-Faltung oder Ausdrucksexpansion im Einzelfall möglich. | `DS_PRE_INCREMENT` |
| `--x` | — | Kein eigener allgemeiner Handler; SDK-Faltung oder Ausdrucksexpansion im Einzelfall möglich. | `DS_PRE_DECREMENT` |
| `x++` | — | Kein eigener allgemeiner Handler; SDK-Faltung oder Ausdrucksexpansion im Einzelfall möglich. | `DS_POST_INCREMENT` |
| `x--` | — | Kein eigener allgemeiner Handler; SDK-Faltung oder Ausdrucksexpansion im Einzelfall möglich. | `DS_POST_DECREMENT` |
| `cast` | — | Kein eigener allgemeiner dynamischer Dispatch; ggf. bereits vom SDK gefaltet/gesenkt. | `DS_CAST` |
| `. (Auswahl)` | — | Kein eigener allgemeiner dynamischer Dispatch; ggf. bereits vom SDK gefaltet/gesenkt. | `DS_SELECT` |
| `%` | — | Kein eigener allgemeiner dynamischer Dispatch; ggf. bereits vom SDK gefaltet/gesenkt. | `DS_MODULO` |
| `<<` | — | Kein eigener allgemeiner dynamischer Dispatch; ggf. bereits vom SDK gefaltet/gesenkt. | `DS_SHIFT_LEFT` |
| `>>` | — | Kein eigener allgemeiner dynamischer Dispatch; ggf. bereits vom SDK gefaltet/gesenkt. | `DS_SHIFT_RIGHT` |
| `>>>` | — | Kein eigener allgemeiner dynamischer Dispatch; ggf. bereits vom SDK gefaltet/gesenkt. | `DS_UNSIGNED_SHIFT_RIGHT` |
| `&` | — | Kein eigener allgemeiner dynamischer Dispatch; ggf. bereits vom SDK gefaltet/gesenkt. | `DS_BITWISE_AND` |
| `^` | — | Kein eigener allgemeiner dynamischer Dispatch; ggf. bereits vom SDK gefaltet/gesenkt. | `DS_BITWISE_XOR` |
| `bitweise oder` | — | Kein eigener allgemeiner dynamischer Dispatch; ggf. bereits vom SDK gefaltet/gesenkt. | `DS_BITWISE_OR` |
| `=` | — | Kein eigener allgemeiner Handler; SDK-Faltung oder Ausdrucksexpansion im Einzelfall möglich. | `DS_ASSIGN` |
| `*=` | — | Kein eigener allgemeiner Handler; SDK-Faltung oder Ausdrucksexpansion im Einzelfall möglich. | `DS_MULTIPLY_ASSIGN` |
| `/=` | — | Kein eigener allgemeiner Handler; SDK-Faltung oder Ausdrucksexpansion im Einzelfall möglich. | `DS_DIVIDE_ASSIGN` |
| `%=` | — | Kein eigener allgemeiner Handler; SDK-Faltung oder Ausdrucksexpansion im Einzelfall möglich. | `DS_MODULO_ASSIGN` |
| `+=` | — | Kein eigener allgemeiner Handler; SDK-Faltung oder Ausdrucksexpansion im Einzelfall möglich. | `DS_PLUS_ASSIGN` |
| `-=` | — | Kein eigener allgemeiner Handler; SDK-Faltung oder Ausdrucksexpansion im Einzelfall möglich. | `DS_MINUS_ASSIGN` |
| `<<=` | — | Kein eigener allgemeiner Handler; SDK-Faltung oder Ausdrucksexpansion im Einzelfall möglich. | `DS_SHIFT_LEFT_ASSIGN` |
| `>>=` | — | Kein eigener allgemeiner Handler; SDK-Faltung oder Ausdrucksexpansion im Einzelfall möglich. | `DS_SHIFT_RIGHT_ASSIGN` |
| `>>>=` | — | Kein eigener allgemeiner Handler; SDK-Faltung oder Ausdrucksexpansion im Einzelfall möglich. | `DS_UNSIGNED_SHIFT_RIGHT_ASSIGN` |
| `bitweise oder =` | — | Kein eigener allgemeiner Handler; SDK-Faltung oder Ausdrucksexpansion im Einzelfall möglich. | `DS_BITWISE_OR_ASSIGN` |
| `^=` | — | Kein eigener allgemeiner Handler; SDK-Faltung oder Ausdrucksexpansion im Einzelfall möglich. | `DS_BITWISE_XOR_ASSIGN` |
| `&=` | — | Kein eigener allgemeiner Handler; SDK-Faltung oder Ausdrucksexpansion im Einzelfall möglich. | `DS_BITWISE_AND_ASSIGN` |

### Mathematik

| MDL-Funktion / Operator | MaterialX-Funktion / Graph | Status und Einschränkung | SDK-Semantik |
|---|---|---|---|
| `math::eval_at_wavelength` | — | Kein expliziter Dispatch; zusammengesetzten Graph oder SDK-Faltung im Einzelfall prüfen. | `DS_INTRINSIC_MATH_EVAL_AT_WAVELENGTH` |
| `math::max_value_wavelength` | — | Kein expliziter Dispatch; zusammengesetzten Graph oder SDK-Faltung im Einzelfall prüfen. | `DS_INTRINSIC_MATH_MAX_VALUE_WAVELENGTH` |
| `math::min_value_wavelength` | — | Kein expliziter Dispatch; zusammengesetzten Graph oder SDK-Faltung im Einzelfall prüfen. | `DS_INTRINSIC_MATH_MIN_VALUE_WAVELENGTH` |
| `math::transpose` | Kandidat: transpose | Kein expliziter Dispatch; Signatur/Semantik/Backend prüfen. | `DS_INTRINSIC_MATH_TRANSPOSE` |
| `math::emission_color` | — | Kein expliziter Dispatch; zusammengesetzten Graph oder SDK-Faltung im Einzelfall prüfen. | `DS_INTRINSIC_MATH_EMISSION_COLOR` |
| `math::int_bits_to_float` | — | Kein expliziter Dispatch; zusammengesetzten Graph oder SDK-Faltung im Einzelfall prüfen. | `DS_INTRINSIC_MATH_INT_BITS_TO_FLOAT` |
| `math::float_bits_to_int` | — | Kein expliziter Dispatch; zusammengesetzten Graph oder SDK-Faltung im Einzelfall prüfen. | `DS_INTRINSIC_MATH_FLOAT_BITS_TO_INT` |
| `math::DX` | — | Kein expliziter Dispatch; zusammengesetzten Graph oder SDK-Faltung im Einzelfall prüfen. | `DS_INTRINSIC_MATH_DX` |
| `math::DY` | — | Kein expliziter Dispatch; zusammengesetzten Graph oder SDK-Faltung im Einzelfall prüfen. | `DS_INTRINSIC_MATH_DY` |

### Zustand

| MDL-Funktion / Operator | MaterialX-Funktion / Graph | Status und Einschränkung | SDK-Semantik |
|---|---|---|---|
| `state::position` | Kandidat: position | Kein expliziter State-Dispatch; Raumkonvention prüfen. | `DS_INTRINSIC_STATE_POSITION` |
| `state::geometry_normal` | Kandidat: normal oder geompropvalue | Kein expliziter State-Dispatch; Shading- vs. geometrische Normale prüfen. | `DS_INTRINSIC_STATE_GEOMETRY_NORMAL` |
| `state::motion` | — | Kein expliziter State-Dispatch; Renderer-/Kontextabhängigkeit bzw. Graphabbildung prüfen. | `DS_INTRINSIC_STATE_MOTION` |
| `state::texture_space_max` | — | Kein expliziter State-Dispatch; Renderer-/Kontextabhängigkeit bzw. Graphabbildung prüfen. | `DS_INTRINSIC_STATE_TEXTURE_SPACE_MAX` |
| `state::tangent_space` | — | Kein expliziter State-Dispatch; Renderer-/Kontextabhängigkeit bzw. Graphabbildung prüfen. | `DS_INTRINSIC_STATE_TANGENT_SPACE` |
| `state::geometry_tangent_u` | Kandidat: tangent oder geompropvalue | Kein expliziter State-Dispatch; geometrischen Bezug prüfen. | `DS_INTRINSIC_STATE_GEOMETRY_TANGENT_U` |
| `state::geometry_tangent_v` | Kandidat: bitangent oder geompropvalue | Kein expliziter State-Dispatch; geometrischen Bezug prüfen. | `DS_INTRINSIC_STATE_GEOMETRY_TANGENT_V` |
| `state::direction` | — | Kein expliziter State-Dispatch; Renderer-/Kontextabhängigkeit bzw. Graphabbildung prüfen. | `DS_INTRINSIC_STATE_DIRECTION` |
| `state::animation_time` | — | Kein expliziter State-Dispatch; Renderer-/Kontextabhängigkeit bzw. Graphabbildung prüfen. | `DS_INTRINSIC_STATE_ANIMATION_TIME` |
| `state::wavelength_base` | — | Kein expliziter State-Dispatch; Renderer-/Kontextabhängigkeit bzw. Graphabbildung prüfen. | `DS_INTRINSIC_STATE_WAVELENGTH_BASE` |
| `state::transform` | — | Kein expliziter State-Dispatch; Renderer-/Kontextabhängigkeit bzw. Graphabbildung prüfen. | `DS_INTRINSIC_STATE_TRANSFORM` |
| `state::transform_point` | Kandidat: transformpoint | Kein expliziter State-Dispatch; Koordinatensysteme prüfen. | `DS_INTRINSIC_STATE_TRANSFORM_POINT` |
| `state::transform_vector` | Kandidat: transformvector | Kein expliziter State-Dispatch; Koordinatensysteme prüfen. | `DS_INTRINSIC_STATE_TRANSFORM_VECTOR` |
| `state::transform_normal` | Kandidat: transformnormal | Kein expliziter State-Dispatch; Koordinatensysteme prüfen. | `DS_INTRINSIC_STATE_TRANSFORM_NORMAL` |
| `state::transform_scale` | — | Kein expliziter State-Dispatch; Renderer-/Kontextabhängigkeit bzw. Graphabbildung prüfen. | `DS_INTRINSIC_STATE_TRANSFORM_SCALE` |
| `state::rounded_corner_normal` | — | Kein expliziter State-Dispatch; Renderer-/Kontextabhängigkeit bzw. Graphabbildung prüfen. | `DS_INTRINSIC_STATE_ROUNDED_CORNER_NORMAL` |
| `state::meters_per_scene_unit` | — | Kein expliziter State-Dispatch; Renderer-/Kontextabhängigkeit bzw. Graphabbildung prüfen. | `DS_INTRINSIC_STATE_METERS_PER_SCENE_UNIT` |
| `state::scene_units_per_meter` | — | Kein expliziter State-Dispatch; Renderer-/Kontextabhängigkeit bzw. Graphabbildung prüfen. | `DS_INTRINSIC_STATE_SCENE_UNITS_PER_METER` |
| `state::object_id` | — | Kein expliziter State-Dispatch; geompropvalue nur mit geeigneter Renderer-Geometrieeigenschaft. | `DS_INTRINSIC_STATE_OBJECT_ID` |
| `state::wavelength_min` | — | Kein expliziter State-Dispatch; Renderer-/Kontextabhängigkeit bzw. Graphabbildung prüfen. | `DS_INTRINSIC_STATE_WAVELENGTH_MIN` |
| `state::wavelength_max` | — | Kein expliziter State-Dispatch; Renderer-/Kontextabhängigkeit bzw. Graphabbildung prüfen. | `DS_INTRINSIC_STATE_WAVELENGTH_MAX` |

### Textur

| MDL-Funktion / Operator | MaterialX-Funktion / Graph | Status und Einschränkung | SDK-Semantik |
|---|---|---|---|
| `tex::width` | — | Kein expliziter dynamischer Texture-Intrinsic-Dispatch; Metadaten/texel/3D-Kontext je nach Operation prüfen. | `DS_INTRINSIC_TEX_WIDTH` |
| `tex::height` | — | Kein expliziter dynamischer Texture-Intrinsic-Dispatch; Metadaten/texel/3D-Kontext je nach Operation prüfen. | `DS_INTRINSIC_TEX_HEIGHT` |
| `tex::depth` | — | Kein expliziter dynamischer Texture-Intrinsic-Dispatch; Metadaten/texel/3D-Kontext je nach Operation prüfen. | `DS_INTRINSIC_TEX_DEPTH` |
| `tex::texel_float` | — | Kein expliziter dynamischer Texture-Intrinsic-Dispatch; Metadaten/texel/3D-Kontext je nach Operation prüfen. | `DS_INTRINSIC_TEX_TEXEL_FLOAT` |
| `tex::texel_float2` | — | Kein expliziter dynamischer Texture-Intrinsic-Dispatch; Metadaten/texel/3D-Kontext je nach Operation prüfen. | `DS_INTRINSIC_TEX_TEXEL_FLOAT2` |
| `tex::texel_float3` | — | Kein expliziter dynamischer Texture-Intrinsic-Dispatch; Metadaten/texel/3D-Kontext je nach Operation prüfen. | `DS_INTRINSIC_TEX_TEXEL_FLOAT3` |
| `tex::texel_float4` | — | Kein expliziter dynamischer Texture-Intrinsic-Dispatch; Metadaten/texel/3D-Kontext je nach Operation prüfen. | `DS_INTRINSIC_TEX_TEXEL_FLOAT4` |
| `tex::texel_color` | — | Kein expliziter dynamischer Texture-Intrinsic-Dispatch; Metadaten/texel/3D-Kontext je nach Operation prüfen. | `DS_INTRINSIC_TEX_TEXEL_COLOR` |
| `tex::texture_isvalid` | — | Kein expliziter dynamischer Texture-Intrinsic-Dispatch; Metadaten/texel/3D-Kontext je nach Operation prüfen. | `DS_INTRINSIC_TEX_TEXTURE_ISVALID` |
| `tex::width_offset` | — | Kein expliziter dynamischer Texture-Intrinsic-Dispatch; Metadaten/texel/3D-Kontext je nach Operation prüfen. | `DS_INTRINSIC_TEX_WIDTH_OFFSET` |
| `tex::height_offset` | — | Kein expliziter dynamischer Texture-Intrinsic-Dispatch; Metadaten/texel/3D-Kontext je nach Operation prüfen. | `DS_INTRINSIC_TEX_HEIGHT_OFFSET` |
| `tex::depth_offset` | — | Kein expliziter dynamischer Texture-Intrinsic-Dispatch; Metadaten/texel/3D-Kontext je nach Operation prüfen. | `DS_INTRINSIC_TEX_DEPTH_OFFSET` |
| `tex::first_frame` | — | Kein expliziter dynamischer Texture-Intrinsic-Dispatch; Metadaten/texel/3D-Kontext je nach Operation prüfen. | `DS_INTRINSIC_TEX_FIRST_FRAME` |
| `tex::last_frame` | — | Kein expliziter dynamischer Texture-Intrinsic-Dispatch; Metadaten/texel/3D-Kontext je nach Operation prüfen. | `DS_INTRINSIC_TEX_LAST_FRAME` |
| `tex::grid_to_object_space` | — | Kein expliziter dynamischer Texture-Intrinsic-Dispatch; Metadaten/texel/3D-Kontext je nach Operation prüfen. | `DS_INTRINSIC_TEX_GRID_TO_OBJECT_SPACE` |

### BSDF / EDF / VDF

| MDL-Funktion / Operator | MaterialX-Funktion / Graph | Status und Einschränkung | SDK-Semantik |
|---|---|---|---|
| `df::dusty_diffuse_reflection_bsdf` | Kandidat: oren_nayar_diffuse_bsdf | Kein spezifischer aktiver DF-Dispatch; Modellunterschiede prüfen. | `DS_INTRINSIC_DF_DUSTY_DIFFUSE_REFLECTION_BSDF` |
| `df::diffuse_transmission_bsdf` | Kandidat: translucent_bsdf | Kein spezifischer aktiver DF-Dispatch; Modellunterschiede prüfen. | `DS_INTRINSIC_DF_DIFFUSE_TRANSMISSION_BSDF` |
| `df::backscattering_glossy_reflection_bsdf` | Kandidat: sheen_bsdf oder generalized_schlick_bsdf | Kein spezifischer aktiver DF-Dispatch; Modellunterschiede prüfen. | `DS_INTRINSIC_DF_BACKSCATTERING_GLOSSY_REFLECTION_BSDF` |
| `df::measured_bsdf` | — | Kein spezifischer aktiver DF-Dispatch; kein direktes Gegenstück nachgewiesen; Messdaten und Renderer beachten. | `DS_INTRINSIC_DF_MEASURED_BSDF` |
| `df::measured_edf` | standard_surface.emission | Nur Intensität; gemessene Richtungsverteilung fehlt. | `DS_INTRINSIC_DF_MEASURED_EDF` |
| `df::spot_edf` | standard_surface.emission | Nur Intensität; Spot-Richtungsverteilung fehlt. | `DS_INTRINSIC_DF_SPOT_EDF` |
| `df::anisotropic_vdf` | Kandidat: anisotropic_vdf | Material-Volumenslot wird nicht übersetzt; Semantik prüfen. | `DS_INTRINSIC_DF_ANISOTROPIC_VDF` |
| `df::fog_vdf` | — | Material-Volumenslot wird nicht übersetzt; VDF-Knoten als Kandidaten prüfen. | `DS_INTRINSIC_DF_FOG_VDF` |
| `df::normalized_mix` | — | Kein spezifischer aktiver DF-Dispatch; mix/add/multiply für BSDF/EDF/VDF; Normalisierung, Clamping und Farbgewichte explizit nachbauen. | `DS_INTRINSIC_DF_NORMALIZED_MIX` |
| `df::clamped_mix` | — | Kein spezifischer aktiver DF-Dispatch; mix/add/multiply für BSDF/EDF/VDF; Normalisierung, Clamping und Farbgewichte explizit nachbauen. | `DS_INTRINSIC_DF_CLAMPED_MIX` |
| `df::measured_curve_layer` | — | Kein spezifischer aktiver DF-Dispatch; layer/mix; gemessene Winkelkurve separat erhalten. | `DS_INTRINSIC_DF_MEASURED_CURVE_LAYER` |
| `df::directional_factor` | — | Faktor wird im aktiven BSDF-Pfad ausdrücklich ausgelassen; Basis bleibt. | `DS_INTRINSIC_DF_DIRECTIONAL_FACTOR` |
| `df::measured_curve_factor` | — | Faktor wird im aktiven BSDF-Pfad ausdrücklich ausgelassen; Basis bleibt. | `DS_INTRINSIC_DF_MEASURED_CURVE_FACTOR` |
| `df::coat_absorption_factor` | — | Kein spezifischer aktiver DF-Dispatch; Absorption/Layer als zusammengesetzter Graph prüfen. | `DS_INTRINSIC_DF_COAT_ABSORPTION_FACTOR` |
| `df::light_profile_power` | — | Kein spezifischer aktiver DF-Dispatch; Ressourcenmetadaten, kein gewöhnlicher BSDF-Knoten. | `DS_INTRINSIC_DF_LIGHT_PROFILE_POWER` |
| `df::light_profile_maximum` | — | Kein spezifischer aktiver DF-Dispatch; Ressourcenmetadaten, kein gewöhnlicher BSDF-Knoten. | `DS_INTRINSIC_DF_LIGHT_PROFILE_MAXIMUM` |
| `df::light_profile_isvalid` | — | Kein spezifischer aktiver DF-Dispatch; Ressourcenmetadaten, kein gewöhnlicher BSDF-Knoten. | `DS_INTRINSIC_DF_LIGHT_PROFILE_ISVALID` |
| `df::bsdf_measurement_isvalid` | — | Kein spezifischer aktiver DF-Dispatch; Ressourcenmetadaten, kein gewöhnlicher BSDF-Knoten. | `DS_INTRINSIC_DF_BSDF_MEASUREMENT_ISVALID` |
| `df::ward_geisler_moroder_bsdf` | — | Kein spezifischer aktiver DF-Dispatch; kein gleichwertiges Gegenstück nachgewiesen. | `DS_INTRINSIC_DF_WARD_GEISLER_MORODER_BSDF` |
| `df::color_normalized_mix` | — | Kein spezifischer aktiver DF-Dispatch; mix/add/multiply für BSDF/EDF/VDF; Normalisierung, Clamping und Farbgewichte explizit nachbauen. | `DS_INTRINSIC_DF_COLOR_NORMALIZED_MIX` |
| `df::color_clamped_mix` | — | Kein spezifischer aktiver DF-Dispatch; mix/add/multiply für BSDF/EDF/VDF; Normalisierung, Clamping und Farbgewichte explizit nachbauen. | `DS_INTRINSIC_DF_COLOR_CLAMPED_MIX` |
| `df::color_weighted_layer` | — | Kein spezifischer aktiver DF-Dispatch; layer/mix/multiply; Farbgewicht und Fresnel separat prüfen. | `DS_INTRINSIC_DF_COLOR_WEIGHTED_LAYER` |
| `df::color_fresnel_layer` | — | Kein spezifischer aktiver DF-Dispatch; layer/mix/multiply; Farbgewicht und Fresnel separat prüfen. | `DS_INTRINSIC_DF_COLOR_FRESNEL_LAYER` |
| `df::color_measured_curve_layer` | — | Kein spezifischer aktiver DF-Dispatch; layer/mix; gemessene Winkelkurve separat erhalten. | `DS_INTRINSIC_DF_COLOR_MEASURED_CURVE_LAYER` |
| `df::measured_factor` | — | Kein spezifischer aktiver DF-Dispatch; Messdaten/Renderer erforderlich, kein direktes Gegenstück nachgewiesen. | `DS_INTRINSIC_DF_MEASURED_FACTOR` |
| `df::chiang_hair_bsdf` | Kandidat: chiang_hair_bsdf | Kein spezifischer aktiver DF-Dispatch; Semantik prüfen. | `DS_INTRINSIC_DF_CHIANG_HAIR_BSDF` |
| `df::microflake_sheen_bsdf` | Kandidat: sheen_bsdf | Kein spezifischer aktiver DF-Dispatch; Näherung prüfen. | `DS_INTRINSIC_DF_MICROFLAKE_SHEEN_BSDF` |
| `df::unbounded_mix` | — | Kein spezifischer aktiver DF-Dispatch; mix/add/multiply für BSDF/EDF/VDF; Normalisierung, Clamping und Farbgewichte explizit nachbauen. | `DS_INTRINSIC_DF_UNBOUNDED_MIX` |
| `df::color_unbounded_mix` | — | Kein spezifischer aktiver DF-Dispatch; mix/add/multiply für BSDF/EDF/VDF; Normalisierung, Clamping und Farbgewichte explizit nachbauen. | `DS_INTRINSIC_DF_COLOR_UNBOUNDED_MIX` |

### Szenendaten

| MDL-Funktion / Operator | MaterialX-Funktion / Graph | Status und Einschränkung | SDK-Semantik |
|---|---|---|---|
| `scene::data_isvalid` | — | Kein scene-Data-Dispatch; geompropvalue nur bei kompatibler Rendererbindung als Kandidat. | `DS_INTRINSIC_SCENE_DATA_ISVALID` |
| `scene::data_lookup_int` | — | Kein scene-Data-Dispatch; geompropvalue nur bei kompatibler Rendererbindung als Kandidat. | `DS_INTRINSIC_SCENE_DATA_LOOKUP_INT` |
| `scene::data_lookup_int2` | — | Kein scene-Data-Dispatch; geompropvalue nur bei kompatibler Rendererbindung als Kandidat. | `DS_INTRINSIC_SCENE_DATA_LOOKUP_INT2` |
| `scene::data_lookup_int3` | — | Kein scene-Data-Dispatch; geompropvalue nur bei kompatibler Rendererbindung als Kandidat. | `DS_INTRINSIC_SCENE_DATA_LOOKUP_INT3` |
| `scene::data_lookup_int4` | — | Kein scene-Data-Dispatch; geompropvalue nur bei kompatibler Rendererbindung als Kandidat. | `DS_INTRINSIC_SCENE_DATA_LOOKUP_INT4` |
| `scene::data_lookup_float` | — | Kein scene-Data-Dispatch; geompropvalue nur bei kompatibler Rendererbindung als Kandidat. | `DS_INTRINSIC_SCENE_DATA_LOOKUP_FLOAT` |
| `scene::data_lookup_float2` | — | Kein scene-Data-Dispatch; geompropvalue nur bei kompatibler Rendererbindung als Kandidat. | `DS_INTRINSIC_SCENE_DATA_LOOKUP_FLOAT2` |
| `scene::data_lookup_float3` | — | Kein scene-Data-Dispatch; geompropvalue nur bei kompatibler Rendererbindung als Kandidat. | `DS_INTRINSIC_SCENE_DATA_LOOKUP_FLOAT3` |
| `scene::data_lookup_float4` | — | Kein scene-Data-Dispatch; geompropvalue nur bei kompatibler Rendererbindung als Kandidat. | `DS_INTRINSIC_SCENE_DATA_LOOKUP_FLOAT4` |
| `scene::data_lookup_color` | — | Kein scene-Data-Dispatch; geompropvalue nur bei kompatibler Rendererbindung als Kandidat. | `DS_INTRINSIC_SCENE_DATA_LOOKUP_COLOR` |
| `scene::data_lookup_uniform_int` | — | Kein scene-Data-Dispatch; geompropvalue nur bei kompatibler Rendererbindung als Kandidat. | `DS_INTRINSIC_SCENE_DATA_LOOKUP_UNIFORM_INT` |
| `scene::data_lookup_uniform_int2` | — | Kein scene-Data-Dispatch; geompropvalue nur bei kompatibler Rendererbindung als Kandidat. | `DS_INTRINSIC_SCENE_DATA_LOOKUP_UNIFORM_INT2` |
| `scene::data_lookup_uniform_int3` | — | Kein scene-Data-Dispatch; geompropvalue nur bei kompatibler Rendererbindung als Kandidat. | `DS_INTRINSIC_SCENE_DATA_LOOKUP_UNIFORM_INT3` |
| `scene::data_lookup_uniform_int4` | — | Kein scene-Data-Dispatch; geompropvalue nur bei kompatibler Rendererbindung als Kandidat. | `DS_INTRINSIC_SCENE_DATA_LOOKUP_UNIFORM_INT4` |
| `scene::data_lookup_uniform_float` | — | Kein scene-Data-Dispatch; geompropvalue nur bei kompatibler Rendererbindung als Kandidat. | `DS_INTRINSIC_SCENE_DATA_LOOKUP_UNIFORM_FLOAT` |
| `scene::data_lookup_uniform_float2` | — | Kein scene-Data-Dispatch; geompropvalue nur bei kompatibler Rendererbindung als Kandidat. | `DS_INTRINSIC_SCENE_DATA_LOOKUP_UNIFORM_FLOAT2` |
| `scene::data_lookup_uniform_float3` | — | Kein scene-Data-Dispatch; geompropvalue nur bei kompatibler Rendererbindung als Kandidat. | `DS_INTRINSIC_SCENE_DATA_LOOKUP_UNIFORM_FLOAT3` |
| `scene::data_lookup_uniform_float4` | — | Kein scene-Data-Dispatch; geompropvalue nur bei kompatibler Rendererbindung als Kandidat. | `DS_INTRINSIC_SCENE_DATA_LOOKUP_UNIFORM_FLOAT4` |
| `scene::data_lookup_uniform_color` | — | Kein scene-Data-Dispatch; geompropvalue nur bei kompatibler Rendererbindung als Kandidat. | `DS_INTRINSIC_SCENE_DATA_LOOKUP_UNIFORM_COLOR` |
| `scene::data_lookup_float4x4` | — | Kein scene-Data-Dispatch; geompropvalue nur bei kompatibler Rendererbindung als Kandidat. | `DS_INTRINSIC_SCENE_DATA_LOOKUP_FLOAT4X4` |
| `scene::data_lookup_uniform_float4x4` | — | Kein scene-Data-Dispatch; geompropvalue nur bei kompatibler Rendererbindung als Kandidat. | `DS_INTRINSIC_SCENE_DATA_LOOKUP_UNIFORM_FLOAT4X4` |

### SDK-DAG

| MDL-Funktion / Operator | MaterialX-Funktion / Graph | Status und Einschränkung | SDK-Semantik |
|---|---|---|---|
| `dag::array_length` | — | Kein eigener generischer Dispatch; SDK-Senkung oder Spezialfall prüfen. | `DS_INTRINSIC_DAG_ARRAY_LENGTH` |
| `dag::decl_cast` | — | Kein eigener generischer Dispatch; SDK-Senkung oder Spezialfall prüfen. | `DS_INTRINSIC_DAG_DECL_CAST` |

### base

| MDL-Funktion / Operator | MaterialX-Funktion / Graph | Status und Einschränkung | SDK-Semantik |
|---|---|---|---|
| `base::coordinate_projection` | — | Rückgabe texture_coordinate_info. Kein eigener Handler; SDK-Ausdrucksexpansion kann einzelne Fälle ermöglichen. | — |
| `base::rotation_translation_scale` | — | Rückgabe float4x4. Kein eigener Handler; SDK-Ausdrucksexpansion kann einzelne Fälle ermöglichen. | — |
| `base::sellmeier_coefficients_ior` | — | Rückgabe color. Kein eigener Handler; SDK-Ausdrucksexpansion kann einzelne Fälle ermöglichen. | — |
| `base::environment_spherical` | — | Rückgabe texture_return. Kein eigener Handler; SDK-Ausdrucksexpansion kann einzelne Fälle ermöglichen. | — |
| `base::sun_and_sky` | — | Rückgabe texture_return. Kein eigener Handler; SDK-Ausdrucksexpansion kann einzelne Fälle ermöglichen. | — |
| `base::perez_sun_and_sky` | — | Rückgabe color. Kein eigener Handler; SDK-Ausdrucksexpansion kann einzelne Fälle ermöglichen. | — |
| `base::file_bump_texture` | — | Rückgabe float3. Kein eigener Handler; SDK-Ausdrucksexpansion kann einzelne Fälle ermöglichen. | — |
| `base::gradient3_texture` | — | Rückgabe texture_return. Kein eigener Handler; SDK-Ausdrucksexpansion kann einzelne Fälle ermöglichen. | — |
| `base::gradient3_bump_texture` | — | Rückgabe float3. Kein eigener Handler; SDK-Ausdrucksexpansion kann einzelne Fälle ermöglichen. | — |
| `base::gradient3_recolor` | — | Rückgabe texture_return. Kein eigener Handler; SDK-Ausdrucksexpansion kann einzelne Fälle ermöglichen. | — |
| `base::checker_bump_texture` | — | Rückgabe float3. Kein eigener Handler; SDK-Ausdrucksexpansion kann einzelne Fälle ermöglichen. | — |
| `base::perlin_noise_bump_texture` | — | Rückgabe float3. Kein eigener Handler; SDK-Ausdrucksexpansion kann einzelne Fälle ermöglichen. | — |
| `base::worley_noise_texture` | — | Rückgabe texture_return. Kein eigener Handler; SDK-Ausdrucksexpansion kann einzelne Fälle ermöglichen. | — |
| `base::worley_noise_bump_texture` | — | Rückgabe float3. Kein eigener Handler; SDK-Ausdrucksexpansion kann einzelne Fälle ermöglichen. | — |
| `base::flow_noise_texture` | — | Rückgabe texture_return. Kein eigener Handler; SDK-Ausdrucksexpansion kann einzelne Fälle ermöglichen. | — |
| `base::flow_noise_bump_texture` | — | Rückgabe float3. Kein eigener Handler; SDK-Ausdrucksexpansion kann einzelne Fälle ermöglichen. | — |
| `base::flake_noise_texture` | — | Rückgabe texture_return. Kein eigener Handler; SDK-Ausdrucksexpansion kann einzelne Fälle ermöglichen. | — |
| `base::flake_noise_bump_texture` | — | Rückgabe float3. Kein eigener Handler; SDK-Ausdrucksexpansion kann einzelne Fälle ermöglichen. | — |
| `base::tile_texture` | — | Rückgabe texture_return. Kein eigener Handler; SDK-Ausdrucksexpansion kann einzelne Fälle ermöglichen. | — |
| `base::tile_bump_texture` | — | Rückgabe float3. Kein eigener Handler; SDK-Ausdrucksexpansion kann einzelne Fälle ermöglichen. | — |
| `base::anisotropy_conversion` | — | Rückgabe anisotropy_return. Kein eigener Handler; SDK-Ausdrucksexpansion kann einzelne Fälle ermöglichen. | — |
| `base::volume_coefficient` | — | Rückgabe color. Kein eigener Handler; SDK-Ausdrucksexpansion kann einzelne Fälle ermöglichen. | — |
| `base::blend_normals` | — | Rückgabe float3. Kein eigener Handler; SDK-Ausdrucksexpansion kann einzelne Fälle ermöglichen. | — |
| `base::lookup_volume_coefficients` | — | Rückgabe volume_coefficients. Kein eigener Handler; SDK-Ausdrucksexpansion kann einzelne Fälle ermöglichen. | — |
| `base::volume_blackbody_emission` | — | Rückgabe color. Kein eigener Handler; SDK-Ausdrucksexpansion kann einzelne Fälle ermöglichen. | — |

## Debug und Kontrollkontext

### Debug

| MDL-Funktion / Operator | MaterialX-Funktion / Graph | Status und Einschränkung | SDK-Semantik |
|---|---|---|---|
| `debug::breakpoint` | — | Debug-/Kontrollfunktion, keine gewöhnliche MaterialX-Shadingoperation; Compiler-/Laufzeitkontext. | `DS_INTRINSIC_DEBUG_BREAKPOINT` |
| `debug::assert` | — | Debug-/Kontrollfunktion, keine gewöhnliche MaterialX-Shadingoperation; Compiler-/Laufzeitkontext. | `DS_INTRINSIC_DEBUG_ASSERT` |
| `debug::print` | — | Debug-/Kontrollfunktion, keine gewöhnliche MaterialX-Shadingoperation; Compiler-/Laufzeitkontext. | `DS_INTRINSIC_DEBUG_PRINT` |

## Umkehrung: MaterialX → MDL

Das MaterialX-Inventar umfasst **221 unterschiedliche `node`-Kategorien** in den Bibliotheksdateien des aktuellen MaterialX-Checkout unter [`libraries`](build/_deps/matconv_materialx-src/libraries), die das Projekt über [`load_materialx_libraries`](src/materialx_utils.h) einbindet. Dazu zählen auch Format-Übersetzungsknoten und der OSL-spezifische Knoten. Überladene `NodeDef`s derselben Kategorie sind zusammengefasst; eigene `NodeGraph`s und externe Erweiterungsbibliotheken sind nicht enthalten. Eine Kategorie ist ein MaterialX-Graphknoten, nicht notwendigerweise eine Funktion oder ein direkter MDL-Aufruf.

Die Zuordnung nennt den nächstliegenden MDL-Ausdruck oder die MDL-Funktionsfamilie. **Direkt** bezeichnet eine semantische Entsprechung, nicht garantierte Unterstützung jeder Überladung. **Näherung/Kandidat** bedeutet abweichende Modelle, Parameter oder Koordinatenkonventionen. **Kein direktes Gegenstück** bedeutet, dass es keinen einzelnen passenden MDL-Aufruf gibt; ein Graph lässt sich eventuell aus mehreren MDL-Ausdrücken aufbauen.

| MaterialX-Node-Kategorien | Umgekehrte MDL-Zuordnung |
|---|---|
| `absval`, `acos`, `asin`, `atan2`, `ceil`, `clamp`, `cos`, `crossproduct`, `distance`, `dot`, `dotproduct`, `exp`, `floor`, `fract`, `ln`, `magnitude`, `max`, `min`, `normalize`, `power`, `safepower`, `round`, `saturate`, `sign`, `sin`, `smoothstep`, `sqrt`, `tan` | Entsprechende Funktionen aus `math::*`; Namensunterschiede: `absval` → `math::abs`, `crossproduct` → `math::cross`, `dot`/`dotproduct` → `math::dot`, `fract` → `math::frac`, `ln` → `math::log`, `magnitude` → `math::length`, `power` → `math::pow`. `safepower` hat zusätzliche Schutzsemantik und ist nicht ohne Wertebereichsprüfung gleichzusetzen. |
| `add`, `plus`, `subtract`, `minus`, `multiply`, `divide`, `modulo` | MDL `+`, `-`, `*`, `/`, `%` beziehungsweise `math::fmod`; Typen und Randfälle beachten. `add`/`plus` und `subtract`/`minus` sind jeweils MaterialX-Varianten derselben Operatorfamilie. |
| `and`, `not`, `or`, `xor` | MDL `&&`, `!`, `||`, `^`; boolesche und bitweise XOR-Signaturen unterscheiden. |
| `ifequal`, `ifgreater`, `ifgreatereq`, `switch` | MDL Vergleichsoperator plus `?:`; `switch` entspricht einer Mehrfachauswahl und muss gegebenenfalls in Vergleiche und verschachtelte Bedingungen expandiert werden. |
| `mix` | Für numerische Werte `math::lerp`; für BSDF/EDF/VDF eine Mischung aus `df`-Funktionen, nicht allgemein äquivalent zu `math::lerp`. |
| `combine2`, `combine3`, `combine4`, `separate2`, `separate3`, `separate4`, `extract`, `convert`, `constant` | MDL-Vektor-/Farbkonstruktoren, Komponenten-/Indexzugriff, Typkonstruktoren und Literale. MaterialX-Überladungen und MDL-Typkonvertierungen sind nicht durchgängig deckungsgleich. |
| `determinant`, `transpose`, `creatematrix`, `invertmatrix` | MDL-Matrixoperationen beziehungsweise `float4x4`-Konstruktion; kein allgemeiner aktiver Übersetzungspfad für alle Signaturen belegt. |
| `invert`, `range`, `remap` | MDL-Arithmetik/Komposition: Invertierung, Skalierung und Offset; `range`/`remap` sind zusammengesetzte Operationen, keine eindeutigen einzelnen MDL-Intrinsics. |
| `bitangent`, `normal`, `position`, `tangent`, `texcoord` | Entsprechende MDL-`state::*`-Funktionen. Raum, UV-Set und Geometriebindung müssen übereinstimmen. |
| `geomcolor`, `geompropvalue`, `geompropvalueuniform`, `viewdirection`, `frame`, `time` | Kandidaten: MDL-`scene::data_lookup_*` beziehungsweise `state::*`; MaterialX-Geometrieeigenschaften, Shader-Kontext und Uniformität sind nicht automatisch gleichwertig. |
| `transformmatrix`, `transformnormal`, `transformpoint`, `transformvector`, `rotate2d`, `rotate3d`, `place2d`, `reflect`, `refract` | MDL-Transform-/Matrixausdrücke oder `math::*`-Operationen als Kandidaten; Koordinatenräume, Normalentransformation und Signaturen prüfen. Keine allgemeine direkte Zuordnung belegt. |
| `image`, `tiledimage`, `hextiledimage`, `latlongimage`, `hextilednormalmap` | MDL `tex::lookup_*` beziehungsweise `base::file_texture` als nächster Bildtextur-Pfad; Projektion, Kachelung, UVs und Rückgabeform können abweichen. |
| `checkerboard` | Kandidat `base::checker_texture`; Filterung, Blur, Raum und Rückgabekanäle sind nicht automatisch identisch. |
| `cellnoise2d`, `cellnoise3d`, `noise2d`, `noise3d`, `unifiednoise2d`, `unifiednoise3d`, `worleynoise2d`, `worleynoise3d`, `fractal2d`, `fractal3d`, `flake2d`, `flake3d`, `randomcolor`, `randomfloat` | MaterialX-Prozeduralfunktionen; MDL-`base::*noise*`-Funktionen sind mögliche Kandidaten, jedoch kein allgemein nachgewiesenes 1:1-Mapping. `base::perlin_noise_texture` ist nur eine Näherung für unterstützte Fälle. |
| `blur`, `bump`, `heighttonormal`, `normalmap`, `triplanarprojection`, `trianglewave` | MDL-Normal-/Textur- und Graphoperationen als Kandidaten; kein einzelnes allgemeines Gegenstück. |
| `circle`, `cloverleaf`, `crosshatch`, `grid`, `hexagon`, `line`, `ramp`, `ramp4`, `ramp_gradient`, `ramplr`, `ramptb`, `splitlr`, `splittb`, `tiledcircles`, `tiledcloverleafs`, `tiledhexagons` | MaterialX-Prozedural-/Musterknoten; kein einzelnes MDL-Intrinsic. Entsprechende MDL-`base::*texture`-Funktionen oder explizite Graphen wären jeweils separat abzubilden. |
| `acescg_to_lin_rec709`, `adobergb_to_lin_rec709`, `g18_rec709_to_lin_rec709`, `g22_ap1_to_lin_rec709`, `g22_rec709_to_lin_rec709`, `lin_adobergb_to_lin_rec709`, `lin_displayp3_to_lin_rec709`, `rec709_display_to_lin_rec709`, `srgb_displayp3_to_lin_rec709`, `srgb_texture_to_lin_rec709` | MaterialX-Color-Management-Konvertierungen; kein einzelner allgemeiner MDL-Funktionsaufruf. Ein passendes Color-Management-System muss dieselbe Quell-/Ziel-Farbraumsemantik abbilden. |
| `colorcorrect`, `contrast`, `hsvadjust`, `hsvtorgb`, `rgbtohsv`, `luminance` | MDL-`math::*`-/Farbgraphen; `luminance` entspricht `math::luminance`, die übrigen Funktionen benötigen gegebenenfalls eine zusammengesetzte Abbildung. |
| `burn`, `difference`, `dodge`, `mask`, `overlay`, `screen`, `matte`, `in`, `inside`, `out`, `outside`, `over`, `disjointover`, `premult`, `unpremult` | Compositing-/Alpha-Operationen; kein direktes MDL-Material- oder DF-Gegenstück. Einzelne Farboperationen können als MDL-Arithmetikgraph aufgebaut werden. |
| `absorption_vdf`, `anisotropic_vdf`, `artistic_ior`, `blackbody`, `burley_diffuse_bsdf`, `chiang_hair_absorption_from_color`, `chiang_hair_bsdf`, `chiang_hair_roughness`, `conductor_bsdf`, `conical_edf`, `deon_hair_absorption_from_melanin`, `dielectric_bsdf`, `generalized_schlick_bsdf`, `generalized_schlick_edf`, `glossiness_anisotropy`, `layer`, `light`, `measured_edf`, `oren_nayar_diffuse_bsdf`, `roughness_anisotropy`, `roughness_dual`, `sheen_bsdf`, `subsurface_bsdf`, `translucent_bsdf`, `uniform_edf` | MDL-`df::*`-Funktionen sind modellabhängige Gegenstücke: etwa Oren–Nayar ↔ diffuse reflection, conductor/generalized Schlick ↔ GGX, sheen ↔ sheen, translucent ↔ diffuse transmission. Das sind teils Näherungen oder nicht implementierte Kandidaten; VDF, Hair, Messdaten und EDF-Verteilungen haben keine allgemeine direkte Abbildung. `blackbody` ist Kandidat für `math::blackbody`. |
| `displacement`, `surface`, `surface_unlit`, `volume` | MDL-Material-/DF-Struktur als nächster Anschluss; Volumen und Displacement werden im Converter nicht allgemein übersetzt. |
| `standard_surface`, `disney_principled`, `gltf_anisotropy_image`, `gltf_colorimage`, `gltf_image`, `gltf_iridescence_thickness`, `gltf_normalmap`, `gltf_pbr`, `open_pbr_anisotropy`, `open_pbr_surface`, `UsdPreviewSurface`, `UsdPrimvarReader`, `UsdTransform2d`, `UsdUVTexture` | Höherwertige MaterialX-/Formatknoten ohne einzelne MDL-Funktion. Sie müssen in Materialparameter, Texturen, Zustandszugriffe und `df::*`-Komponenten zerlegt werden; dabei sind Modell- und Formatunterschiede zu beachten. |
| `open_pbr_surface_to_standard_surface`, `standard_surface_to_UsdPreviewSurface`, `standard_surface_to_gltf_pbr`, `standard_surface_to_open_pbr_surface` | MaterialX-Konvertierungsgraphen zwischen Materialmodellen; kein einzelner MDL-Funktionsaufruf. Für MDL muss das jeweilige Ein-/Ausgangsmodell separat umgesetzt werden. |
| `LamaAdd`, `LamaConductor`, `LamaDielectric`, `LamaDiffuse`, `LamaEmission`, `LamaGeneralizedSchlick`, `LamaIridescence`, `LamaLayer`, `LamaMix`, `LamaSSS`, `LamaSheen`, `LamaSurface`, `LamaTranslucent` | MaterialX-Lama-Closure-Bibliothek; ähnliche MDL-`df::*`-Familien wie oben, aber keine pauschale Funktionsgleichheit. Parameter und Closure-Komposition einzeln vergleichen. |
| `surfacematerial`, `volumematerial` | MaterialX-Ausgabe-/Material-Wrapper, keine MDL-Funktion; auf MDL-Materialstruktur abbilden. |
| `directional_light`, `point_light`, `spot_light`, `facingratio`, `gooch_shade` | Licht- und NPR-Knoten; kein direktes Gegenstück in der hier inventarisierten MDL-Shading-Funktionsmatrix. |
| `osl_set_ci` | OSL-spezifischer Implementierungsknoten; nicht als portabler MaterialX-Knoten und ohne direktes MDL-Gegenstück behandeln. |

## Weitere Grenzen

- `surface`, Backface, Opazität, Thin-Walled, Normalen, IOR und Displacement werden nur soweit ihre Ausdrücke darstellbar sind abgebildet; Volumen und Hair nicht allgemein.
- Lokale Variablen, Zuweisungen und dynamischer Kontrollfluss besitzen keine allgemeine AST-zu-Graph-Übersetzung. Spezielle UV-Inlining-Fälle und SDK-Faltung sind keine allgemeine Unterstützung.
- MaterialX→MDL verwendet den MaterialX-MDL-Shadergenerator. Die erste Matrix beschreibt MDL→MaterialX; die Umkehrmatrix ist ein Funktionsinventar mit semantischen Kandidaten und keine Zusicherung, dass der Converter jeden MaterialX-Knoten verarbeitet.
- Der Schnellvergleich mit 25 Materialien bestätigt nur, dass die betreffenden Konvertierungs- und Renderläufe durchliefen; er belegt keine allgemeine Äquivalenz.

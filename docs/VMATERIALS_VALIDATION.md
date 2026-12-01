# vMaterials: Prüfung und Todo

## Umfang und Stand

- Korpus: `/Users/michael/Documents/mdl/vMaterials_2`, 315 MDL-Dateien.
  Importierte `mdlbase`-Module sind Abhängigkeiten, nicht automatisch
  Testmaterialien. Ein Modul kann mehrere Materialien exportieren.
- Stand: 24 von 315 MDL-Dateien vollständig konvertiert und beidseitig
  gerendert, mit 43 exportierten Materialien. Ein weiteres Modul,
  `Ceramic_Tiles_Glazed_Diamond`, ist angefangen: 13 seiner 27 Exporte sind
  beidseitig gerendert. Damit bleiben 291 Dateien ganz oder teilweise zu
  rendern; einzelne Sichtbefunde müssen zusätzlich erneut geprüft werden.
- Kriterien: Konvertierungswarnungen und Bildvergleich getrennt bewerten.
  Ein Exit-Code 0 oder ein ähnliches Bild bedeutet keine verlustfreie
  Konvertierung. Hier sind Bildurteile vorläufige Sichtprüfungen, keine
  Vergleiche mit festgelegter numerischer Toleranz.
- Daten und Logs: `build/vmaterials-validation/<Kategorie>/<Modul>/`; bei
  mehreren Exporten je ein Unterordner. Die Dateien unter `build/` sind
  lokale, nicht versionierte Ergebnisse.
- Renderer: angepasster `df_native` aus `tools/df_native`, überprüft über
  das Symbol `lookup_bsdf_table`. Beide Seiten: gleiche HDR-Umgebung,
  256 × 256, 16 Samples, Instance Compilation (`--nocc`), ein Thread.
  Rauschen und die dokumentierten Renderergrenzen berücksichtigen.

## Erste fünf Materialien

| MDL-Datei / Material | Konvertierung | Visueller Befund | Status |
|---|---|---|---|
| `Gems/Alexandrite.mdl` / `Alexandrite` | Erfolgreich, 7 Warnungen | Sieht ähnlich aus | Nicht verlustfrei; offen |
| `Gems/Amethyst.mdl` / `Amethyst` | Erfolgreich, 6 Warnungen | Roundtrip dunkel statt transparent | Durchgefallen |
| `Gems/Ametrine.mdl` / `Ametrine` | Erfolgreich, 18 Warnungen | Original zeigt Muster, Roundtrip kaum | Durchgefallen |
| `Gems/Aquamarine.mdl` / `Aquamarine` | Erfolgreich, 4 Warnungen | Sieht ähnlich aus | Nicht verlustfrei; offen |
| `Gems/Citrine.mdl` / `Citrine` | Erfolgreich, 6 Warnungen | Roundtrip dunkel statt transparent | Durchgefallen |

Alle zehn Render-Aufrufe und alle fünf Roundtrips endeten mit Exit-Code 0.
Die Warnungen stehen im jeweiligen `conversion.log`; die Bilder heißen
`original.png` und `roundtrip.png`. Die Bildursachen sind noch nicht durch
Shader-Vergleiche isoliert.

## Weitere vollständig gerenderte Dateien

Die Status und Warnungszahlen stammen aus den lokalen Dateien. Die
Sichturteile wurden aus dem bisherigen Sitzungsverlauf rekonstruiert;
sie sind vorläufig und nicht aus Exit-Codes oder Warnungen abgeleitet.
Wo kein genauer Einzelbefund überliefert ist, bleibt er offen.

| MDL-Datei / Material | Warnungen | Vorläufiger visueller Befund |
|---|---:|---|
| `Gems/Diamond.mdl` / `Diamond` | 7 | Sichtbare Abweichung |
| `Gems/Emerald.mdl` / `Emerald` | 4 | Sieht ähnlich aus |
| `Gems/Garnet.mdl` / `Garnet` | 6 | Sichtbare Abweichung |
| `Gems/Iolite.mdl` / `Iolite` | 4 | Sieht ähnlich aus |
| `Gems/Jade.mdl` / `Jade` | 5 | Sieht ähnlich aus |
| `Gems/Morganite.mdl` / `Morganite` | 4 | Sieht ähnlich aus |
| `Gems/Onyx.mdl` / `Onyx` | 7 | Sichtbare Abweichung |
| `Gems/Pearl.mdl` / `Pearl` | 5 | Sichtbare Abweichung |
| `Gems/Peridot.mdl` / `Peridot` | 4 | Sieht ähnlich aus |
| `Gems/Ruby.mdl` / `Ruby` | 6 | Sichtbare Abweichung |
| `Gems/Sapphire.mdl` / `Sapphire` | 6 | Roundtrip dunkel statt transparent |
| `Gems/Tanzanite.mdl` / `Tanzanite` | 4 | Sieht ähnlich aus |
| `Gems/Topaz.mdl` / `Topaz` | 6 | Roundtrip dunkel statt transparent |
| `Gems/Tourmaline.mdl` / `Tourmaline` | 32 | Geringere Farb- und Transparenzwirkung |
| `Gems/Turquoise.mdl` / `Turquoise` | 26 | Roundtrip erheblich dunkler |
| `Gems/Turquoise.mdl` / `Turquoise_Mineral` | 30 | Roundtrip deutlich heller und weniger türkis |
| `Gems/Turquoise.mdl` / `Turquoise_Blueish_Green` | 30 | Roundtrip deutlich heller und weniger türkis |
| `Gems/Turquoise.mdl` / `Turquoise_Apple_Green` | 30 | Einzelbefund nicht überliefert; Sichtprüfung offen |
| `Gems/Zircon.mdl` / `Zircon` | 6 | Roundtrip dunkel statt transparent |
| `Carpet/Carpet_Woven.mdl` / alle 7 Exporte | je 13 | Sieht jeweils ähnlich aus |
| `Carpet/Fabric_Carpet_Long_Floor.mdl` / alle 8 Exporte | je 14 | Sieht jeweils ähnlich aus |
| `Carpet/Rug_Carpet.mdl` / `Rug_Carpet_Base` | 27 | Roundtrip deutlich heller und glänzender |
| `Carpet/Rug_Carpet.mdl` / `Rug_Carpet_Hexagonal`, `Rug_Carpet_Honeycomb`, `Rug_Carpet_Lines` | je 15 | Roundtrips glänzender |

Alle aufgeführten Exporte haben laut `status.txt` Exit-Code 0 für
Konvertierung und beide Renderings. Auch die ähnlich aussehenden Materialien
haben Warnungen und sind nicht als verlustfrei bestätigt.

## Angefangen: Ceramic Tiles Glazed Diamond

`Ceramic/Ceramic_Tiles_Glazed_Diamond.mdl`: 13 von 27 Exporten haben
erfolgreiche Konvertierungen und beide Renderings; jeweils 12 Warnungen.
Bei der bisherigen Sichtprüfung fehlten Muster und die Roundtrips waren
meist dunkel. Ein genauer Einzelbefund ist nicht für jede Variante
überliefert:

- `Ceramic_Tiles_Glazed_Diamond`
- `Ceramic_Tiles_Diamond_Antique_White`
- `Ceramic_Tiles_Diamond_Antique_White_Dirty`
- `Ceramic_Tiles_Diamond_Black`
- `Ceramic_Tiles_Diamond_Black_Matte`
- `Ceramic_Tiles_Diamond_Black_Matte_Rough`
- `Ceramic_Tiles_Diamond_Dark_Blue_New_Matte`
- `Ceramic_Tiles_Diamond_Dark_Blue_Varied_New`
- `Ceramic_Tiles_Diamond_Graphite`
- `Ceramic_Tiles_Diamond_Graphite_Matte`
- `Ceramic_Tiles_Diamond_Graphite_Varied`
- `Ceramic_Tiles_Diamond_Green`
- `Ceramic_Tiles_Diamond_White_Matte`

`Ceramic_Tiles_Diamond_Green_Matte`: Konvertierung erfolgreich, aber das
Original-Rendering wurde für die Pause unterbrochen (`original=142`).
Das Bildpaar und die Sichtprüfung fehlen. Die übrigen 13 Exporte sind noch
nicht begonnen.

## Nachprüfung: Screen und 2×2-Matrix

Am 2. Dezember wurden `color_layer_screen` und 2×2-Matrixprodukte für
MDL → MaterialX ergänzt. Bei `Turquoise_Mineral` enthält der neue Graph beide
Operationen; die Konvertierungswarnungen gingen von 30 auf 16 zurück.
Die ursprünglichen Ergebnisse in der Tabelle bleiben als historischer
Teststand erhalten.

Der neue Roundtrip liegt unter `build/turquoise_screen_matrix_check.png`,
Graph und Log unter demselben Präfix. Bei gleichen Einstellungen
(256 × 256, 16 Samples) ist er sichtbar näher am Original, aber weiterhin
abweichend. Der mittlere absolute RGB-Fehler im Kugelinneren (Kreismaske,
8-Bit-Kanäle) sank von 50,81 / 39,91 / 46,28 auf 16,08 / 26,96 / 34,95.
Das ist eine einzelne, verrauschte Stichprobe, kein allgemeiner
Qualitätsnachweis. Die übrigen betroffenen Varianten und verbleibenden
Warnungen sind noch nicht erneut geprüft.

## Todo: MDL → MaterialX

- [x] `color_layer_screen` und 2×2-Matrixprodukte ergänzen; mit synthetischen
  Fällen und `Turquoise_Mineral` prüfen.
- [ ] `df::color_fresnel_layer` und den diffusen Ersatz untersuchen und, wo
  semantisch möglich, korrekt abbilden. Betroffen unter anderem: Amethyst,
  Citrine, Diamond, Garnet, Ruby.
- [ ] `base::flow_noise_texture` und dessen `texture_return.mono` untersuchen;
  passendes Graph-Template oder explizit dokumentierte Grenze erarbeiten.
  Betroffen unter anderem: Ametrine und Tourmaline, deren Schichtgewicht
  aktuell ersatzweise 0,5 ist; bei Onyx auch `texture_return.tint` prüfen.
- [ ] `base::anisotropy_return.roughness_u` und `.roughness_v` sowie GGX-Rauheit
  korrekt übersetzen. Betroffen unter anderem: Alexandrite, Ametrine,
  Tourmaline, Turquoise und Rug Carpet Base.
- [ ] Umgang mit `simple_glossy` und Fresnel-/gewichteten BSDF-Schichten
  prüfen; aktuelle `standard_surface`-Näherungen sind nicht exakt.
  Betroffen: Alexandrite, Ametrine, Aquamarine.
- [ ] IOR-Bedingung und Abbe-Dispersion untersuchen. Betroffen unter anderem:
  Amethyst, Citrine, Diamond, Garnet, Ruby. MaterialX-Zielmöglichkeiten und
  tatsächliche Grenzen nachweisen.
- [ ] `volume.absorption_coefficient` und `volume.scattering_coefficient`
  untersuchen; mögliche Zielabbildung und Grenzen prüfen.
- [ ] `ceramic_tiles_return` und seine ausgelassenen Felder `diffuse`, `dirt`,
  `glazing_roughness` und `normal` untersuchen; geeignete Übersetzung oder
  Graph-Templates erarbeiten.
- [ ] Textur- und Normalenübersetzung untersuchen: `file_bump_texture`,
  `flake_noise_bump_texture`, `flake_noise_texture`, nicht konstante
  Texturressourcen, `rounded_corner_normal`, UV-Fallback und unabhängig
  geschichtete Normalen. Bei Carpet Long Floor auch `nonrepeat_lookup` prüfen.
- [ ] `diffuse_transmission_bsdf`, ausgelassene bedingte Zweige und nicht
  unterstützte Materialparameter anhand der Turquoise- und Carpet-Warnungen
  untersuchen. Die Screen- und Matrixänderungen bei weiteren betroffenen
  Varianten nachprüfen.
- [ ] `measured_curve_factor` und nicht darstellbaren BSDF-Tint untersuchen
  (Diamond bzw. Pearl).
- [ ] Nach Korrekturen die betroffenen Materialien erneut rendern und mit
  geeigneten Tests absichern.
- [ ] `Turquoise_Apple_Green` erneut sichten. Bei
  `Ceramic_Tiles_Diamond_Green_Matte` das unterbrochene Rendering wiederholen
  und anschließend die 13 noch nicht begonnenen Exporte prüfen.
- [ ] Alle verbleibenden Dateien und ihre exportierten Materialien
  schrittweise prüfen; nach fünf Dateien oder 20 Minuten pausieren und vor
  der Fortsetzung fragen.

## Nachrangig: Rückweg und ungeklärte Bildabweichungen

- [ ] Für die beobachteten Bildabweichungen die jeweiligen MDL- und
  MaterialX-Shader untersuchen und Ursachen zwischen Hinweg, Rückweg und
  Renderer eingrenzen. Besonders die transparenten Gems, Rug Carpet und
  Ceramic Tiles berücksichtigen.
- [ ] Bestätigte MaterialX → MDL-Fehler hier ergänzen und nach den Aufgaben
  für MDL → MaterialX bearbeiten. Bisher ist keiner als Ursache nachgewiesen.

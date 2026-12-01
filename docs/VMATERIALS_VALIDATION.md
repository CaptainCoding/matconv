# vMaterials: Prüfung und Todo

## Umfang und Stand

- Korpus: `/Users/michael/Documents/mdl/vMaterials_2`, 315 MDL-Dateien.
  Importierte `mdlbase`-Module sind Abhängigkeiten, nicht automatisch
  Testmaterialien. Ein Modul kann mehrere Materialien exportieren.
- Stand: 5 MDL-Dateien geprüft; 310 Dateien noch nicht geprüft.
  Die Prüfung zusätzlicher Exporte muss pro Modul erfasst werden.
- Kriterien: Konvertierungswarnungen und Bildvergleich getrennt bewerten.
  Ein Exit-Code 0 oder ein ähnliches Bild bedeutet keine verlustfreie
  Konvertierung. Hier sind Bildurteile vorläufige Sichtprüfungen, keine
  Vergleiche mit festgelegter numerischer Toleranz.
- Daten und Logs: `build/vmaterials-validation/Gems/<Material>/`.
  Die Dateien unter `build/` sind lokale, nicht versionierte Ergebnisse.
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

## Todo: MDL → MaterialX

- [ ] `df::color_fresnel_layer` und den diffusen Ersatz untersuchen und, wo
  semantisch möglich, korrekt abbilden. Betroffen: Amethyst, Citrine.
- [ ] `base::flow_noise_texture` und dessen `texture_return.mono` untersuchen;
  passendes Graph-Template oder explizit dokumentierte Grenze erarbeiten.
  Betroffen: Ametrine, dessen Schichtgewicht aktuell ersatzweise 0,5 ist.
- [ ] `base::anisotropy_return.roughness_u` und `.roughness_v` sowie GGX-Rauheit
  korrekt übersetzen. Betroffen: Alexandrite, Ametrine.
- [ ] Umgang mit `simple_glossy` und Fresnel-/gewichteten BSDF-Schichten
  prüfen; aktuelle `standard_surface`-Näherungen sind nicht exakt.
  Betroffen: Alexandrite, Ametrine, Aquamarine.
- [ ] IOR-Bedingung und Abbe-Dispersion untersuchen. Betroffen: Amethyst,
  Citrine. MaterialX-Zielmöglichkeiten und tatsächliche Grenzen nachweisen.
- [ ] `volume.absorption_coefficient` untersuchen. Die fünf Materialien
  melden dessen Auslassung; mögliche Zielabbildung und Grenzen prüfen.
- [ ] Nach Korrekturen die betroffenen Materialien erneut rendern und mit
  geeigneten Tests absichern.
- [ ] Verbleibende 310 MDL-Dateien und ihre exportierten Materialien
  schrittweise prüfen; nach fünf Dateien oder 20 Minuten pausieren.

## Nachrangig: Rückweg und ungeklärte Bildabweichungen

- [ ] Für die Bildabweichungen von Amethyst, Ametrine und Citrine die
  jeweiligen MDL- und MaterialX-Shader untersuchen und Ursachen zwischen
  Hinweg, Rückweg und Renderer eingrenzen.
- [ ] Bestätigte MaterialX → MDL-Fehler hier ergänzen und nach den Aufgaben
  für MDL → MaterialX bearbeiten. Bisher ist keiner als Ursache nachgewiesen.

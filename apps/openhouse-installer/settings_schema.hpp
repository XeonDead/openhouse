#pragma once

#include <nlohmann/json.hpp>

#include <stdexcept>

namespace openhouse::installer {

inline bool AddVivePro2Defaults(nlohmann::ordered_json& settings) {
  if (!settings.is_object()) throw std::runtime_error("lighthouse default.vrsettings isn't a JSON object");
  auto& section = settings["vivepro2"];
  if (!section.is_object()) {
    if (!section.is_null()) throw std::runtime_error("lighthouse default.vrsettings has a non-object vivepro2 section");
    section = nlohmann::ordered_json::object();
  }
  bool changed = false;
  if (!section.contains("resolution")) {
    section["resolution"] = 5;
    changed = true;
  }
  if (!section.contains("noiseCancel")) {
    section["noiseCancel"] = false;
    changed = true;
  }
  if (!section.contains("volume")) {
    section["volume"] = 80;
    changed = true;
  }
  if (!section.contains("micMuted")) {
    section["micMuted"] = false;
    changed = true;
  }
  if (!section.contains("volumeLimit")) {
    section["volumeLimit"] = true;
    changed = true;
  }
  if (!section.contains("volumeLimitPercent")) {
    section["volumeLimitPercent"] = 80;
    changed = true;
  }
  if (!section.contains("soundBoost")) {
    section["soundBoost"] = false;
    changed = true;
  }
  if (!section.contains("useStockDisplay")) {
    section["useStockDisplay"] = false;
    changed = true;
  }
  return changed;
}

}  // namespace openhouse::installer

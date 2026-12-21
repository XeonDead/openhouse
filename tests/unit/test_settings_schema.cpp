#include <gtest/gtest.h>

#include "settings_schema.hpp"

namespace {
using nlohmann::ordered_json;
using openhouse::installer::AddVivePro2Defaults;

TEST(VivePro2Settings, AddsDefaultsOnce) {
  ordered_json settings = {{"driver_lighthouse", {{"enable", true}}}};
  ASSERT_TRUE(AddVivePro2Defaults(settings));
  EXPECT_EQ(settings["vivepro2"]["resolution"], 5);
  EXPECT_EQ(settings["vivepro2"]["noiseCancel"], false);
  EXPECT_EQ(settings["vivepro2"]["useStockDisplay"], false);
  EXPECT_EQ(settings["driver_lighthouse"]["enable"], true);

  const ordered_json added = settings;
  EXPECT_FALSE(AddVivePro2Defaults(settings));
  EXPECT_EQ(settings, added);
}

TEST(VivePro2Settings, PreservesConfiguredValues) {
  ordered_json settings = {{"vivepro2", {{"resolution", 2}, {"noiseCancel", true}, {"useStockDisplay", true}}}};
  EXPECT_FALSE(AddVivePro2Defaults(settings));
  EXPECT_EQ(settings["vivepro2"]["resolution"], 2);
  EXPECT_EQ(settings["vivepro2"]["noiseCancel"], true);
  EXPECT_EQ(settings["vivepro2"]["useStockDisplay"], true);

  settings["vivepro2"].erase("noiseCancel");
  settings["vivepro2"].erase("useStockDisplay");
  EXPECT_TRUE(AddVivePro2Defaults(settings));
  EXPECT_EQ(settings["vivepro2"]["resolution"], 2);
  EXPECT_EQ(settings["vivepro2"]["noiseCancel"], false);
  EXPECT_EQ(settings["vivepro2"]["useStockDisplay"], false);
}

TEST(VivePro2Settings, RejectsInvalidJsonWithoutChangingIt) {
  ordered_json settings = ordered_json::array();
  EXPECT_THROW(AddVivePro2Defaults(settings), std::runtime_error);
  EXPECT_TRUE(settings.is_array());

  settings = {{"vivepro2", 4}};
  EXPECT_THROW(AddVivePro2Defaults(settings), std::runtime_error);
  EXPECT_EQ(settings["vivepro2"], 4);
}

}  // namespace

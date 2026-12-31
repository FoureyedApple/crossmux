#pragma once

#include "components/themes/lyra/LyraTheme.h"

class GfxRenderer;

namespace SimpleHomeMetrics {
constexpr ThemeMetrics values = [] {
  ThemeMetrics v = LyraMetrics::values;
  v.homeTopPadding = 34;
  v.homeCoverHeight = 600;
  v.homeCoverTileHeight = 640;
  v.homeRecentBooksCount = 10;
  v.buttonHintsHeight = 0;
  return v;
}();
}  // namespace SimpleHomeMetrics

// Minimal home: one large centered cover (title/author below, dots for the
// recent-book position) and a four-cell bottom menu whose cells line up with
// the four front buttons. HomeActivity owns the direct-button behaviour;
// this theme only draws.
class SimpleHomeTheme final : public LyraTheme {
 public:
  void drawRecentBookCover(GfxRenderer& renderer, Rect rect, const std::vector<RecentBook>& recentBooks,
                           int selectorIndex, bool& coverRendered, bool& coverBufferStored, bool& bufferRestored,
                           std::function<bool()> storeCoverBuffer) const override;
  void drawHomeMenu(GfxRenderer& renderer, Rect rect, int buttonCount, int selectedIndex,
                    const std::function<std::string(int index)>& buttonLabel,
                    const std::function<UIIcon(int index)>& rowIcon) const override;
};

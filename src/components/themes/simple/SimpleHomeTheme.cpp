#include "SimpleHomeTheme.h"

#include <Bitmap.h>
#include <GfxRenderer.h>
#include <HalStorage.h>

#include <algorithm>
#include <string>
#include <vector>

#include "RecentBooksStore.h"
#include "components/UITheme.h"
#include "components/icons/cover.h"
#include "fontIds.h"

namespace {
constexpr int kCoverWidth = 320;
constexpr int kCoverHeight = 440;
constexpr int kCoverTopPadding = 16;
constexpr int kCornerRadius = 6;
constexpr int kDotSize = 8;
constexpr int kDotGap = 6;
constexpr int kMenuHeight = 104;
constexpr int kMenuIconSize = 32;

void drawCover(const GfxRenderer& renderer, const RecentBook& book, int x, int y) {
  if (!book.coverBmpPath.empty()) {
    const std::string coverPath = UITheme::getCoverThumbPath(
        book.coverBmpPath, renderer.toNativeUiLength(SimpleHomeMetrics::values.homeCoverHeight));
    HalFile file;
    if (Storage.openFileForRead("HOME", coverPath, file)) {
      Bitmap bitmap(file);
      if (bitmap.parseHeaders() == BmpReaderError::Ok && renderer.bitmapUiWidth(bitmap) > 0 &&
          renderer.bitmapUiHeight(bitmap) > 0) {
        const float scale = std::min({1.0f, static_cast<float>(kCoverWidth) / renderer.bitmapUiWidth(bitmap),
                                      static_cast<float>(kCoverHeight) / renderer.bitmapUiHeight(bitmap)});
        const int drawWidth = std::max(1, static_cast<int>(renderer.bitmapUiWidth(bitmap) * scale));
        const int drawHeight = std::max(1, static_cast<int>(renderer.bitmapUiHeight(bitmap) * scale));
        const int drawX = x + (kCoverWidth - drawWidth) / 2;
        const int drawY = y + (kCoverHeight - drawHeight) / 2;
        renderer.drawBitmap(bitmap, drawX, drawY, drawWidth, drawHeight);
        renderer.maskRoundedRectOutsideCorners(drawX, drawY, drawWidth, drawHeight, kCornerRadius, Color::White);
        renderer.drawRoundedRect(drawX, drawY, drawWidth, drawHeight, 1, kCornerRadius, true);
        return;
      }
    }
  }
  renderer.drawRoundedRect(x, y, kCoverWidth, kCoverHeight, 1, kCornerRadius, true);
  renderer.drawIcon(CoverIcon, x + (kCoverWidth - kMenuIconSize) / 2, y + kCoverHeight / 2 - kMenuIconSize / 2,
                    kMenuIconSize);
}

void drawCentered(const GfxRenderer& renderer, int fontId, int y, const std::string& text, int maxWidth,
                  EpdFontFamily::Style style = EpdFontFamily::REGULAR) {
  if (text.empty()) return;
  const std::string shown = renderer.truncatedText(fontId, text.c_str(), maxWidth, style);
  const int width = renderer.getTextWidth(fontId, shown.c_str(), style);
  renderer.drawText(fontId, (renderer.getScreenWidth() - width) / 2, y, shown.c_str(), true, style);
}
}  // namespace

void SimpleHomeTheme::drawRecentBookCover(GfxRenderer& renderer, Rect rect,
                                          const std::vector<RecentBook>& recentBooks, int selectorIndex,
                                          bool& coverRendered, bool& coverBufferStored, bool& bufferRestored,
                                          std::function<bool()> storeCoverBuffer) const {
  (void)bufferRestored;
  (void)storeCoverBuffer;
  coverBufferStored = false;
  if (recentBooks.empty()) {
    drawEmptyRecents(renderer, rect);
    coverRendered = true;
    return;
  }

  const int bookCount = static_cast<int>(recentBooks.size());
  const int centerIndex = std::clamp(selectorIndex, 0, bookCount - 1);
  const RecentBook& book = recentBooks[centerIndex];

  const int coverX = (renderer.getScreenWidth() - kCoverWidth) / 2;
  const int coverY = rect.y + kCoverTopPadding;
  drawCover(renderer, book, coverX, coverY);

  int textY = coverY + kCoverHeight + 14;
  drawCentered(renderer, UI_12_FONT_ID, textY, book.title, renderer.getScreenWidth() - 48, EpdFontFamily::BOLD);
  textY += renderer.getLineHeight(UI_12_FONT_ID) + 4;
  drawCentered(renderer, UI_10_FONT_ID, textY, book.author, renderer.getScreenWidth() - 48);
  textY += renderer.getLineHeight(UI_10_FONT_ID) + 10;

  if (bookCount > 1) {
    const int dotsWidth = bookCount * kDotSize + (bookCount - 1) * kDotGap;
    int dotX = (renderer.getScreenWidth() - dotsWidth) / 2;
    for (int i = 0; i < bookCount; ++i) {
      if (i == centerIndex) {
        renderer.fillRect(dotX, textY, kDotSize, kDotSize, true);
      } else {
        renderer.drawRect(dotX, textY, kDotSize, kDotSize, true);
      }
      dotX += kDotSize + kDotGap;
    }
  }
  coverRendered = true;
}

void SimpleHomeTheme::drawHomeMenu(GfxRenderer& renderer, Rect rect, int buttonCount, int selectedIndex,
                                   const std::function<std::string(int index)>& buttonLabel,
                                   const std::function<UIIcon(int index)>& rowIcon) const {
  (void)rect;
  (void)selectedIndex;  // No cursor: each cell is a front button, pressed directly.
  if (buttonCount <= 0) return;

  const int rowY = renderer.getScreenHeight() - kMenuHeight;
  const int cellWidth = renderer.getScreenWidth() / buttonCount;
  renderer.drawLine(0, rowY, renderer.getScreenWidth(), rowY, 1, true);

  for (int i = 0; i < buttonCount; ++i) {
    const int cellX = i * cellWidth;
    if (i > 0) renderer.drawLine(cellX, rowY + 12, cellX, renderer.getScreenHeight() - 12, 1, true);

    if (rowIcon != nullptr) {
      const uint8_t* icon = iconForName(rowIcon(i), kMenuIconSize);
      if (icon != nullptr) {
        renderer.drawIcon(icon, cellX + (cellWidth - kMenuIconSize) / 2, rowY + 14, kMenuIconSize);
      }
    }
    if (buttonLabel != nullptr) {
      const std::string label = renderer.truncatedText(UI_10_FONT_ID, buttonLabel(i).c_str(), cellWidth - 8);
      const int labelWidth = renderer.getTextWidth(UI_10_FONT_ID, label.c_str());
      renderer.drawText(UI_10_FONT_ID, cellX + (cellWidth - labelWidth) / 2, rowY + 14 + kMenuIconSize + 8,
                        label.c_str(), true);
    }
  }
}

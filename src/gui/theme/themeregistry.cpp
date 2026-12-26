/*
 * Fooyin
 * Copyright © 2024, Luke Taylor <luket@pm.me>
 *
 * Fooyin is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * Fooyin is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with Fooyin.  If not, see <http://www.gnu.org/licenses/>.
 *
 */

#include <gui/theme/themeregistry.h>

#include <QFontDatabase>
#include <QJsonObject>

using namespace Qt::StringLiterals;

namespace Fooyin {
namespace {
struct ThemeColours
{
    QRgb windowText;
    QRgb disabledText;
    QRgb button;
    QRgb light;
    QRgb midlight;
    QRgb dark;
    QRgb mid;
    QRgb base;
    QRgb window;
    QRgb shadow;
    QRgb highlight;
    QRgb disabledHighlight;
    QRgb highlightedText;
    QRgb link;
    QRgb linkVisited;
    QRgb alternateBase;
    QRgb toolTipBase;
    QRgb toolTipText;
    QRgb placeholderText;
    QRgb brightText{0xff0000};
};

FyTheme makeTheme(const QString& name, int id, int index, const ThemeColours& colours)
{
    FyTheme theme;
    theme.id    = id;
    theme.index = index;
    theme.name  = name;

    theme.colours = {{PaletteKey{QPalette::WindowText}, QColor(colours.windowText)},
                     {PaletteKey{QPalette::WindowText, QPalette::Disabled}, QColor(colours.disabledText)},
                     {PaletteKey{QPalette::Button}, QColor(colours.button)},
                     {PaletteKey{QPalette::Light}, QColor(colours.light)},
                     {PaletteKey{QPalette::Midlight}, QColor(colours.midlight)},
                     {PaletteKey{QPalette::Dark}, QColor(colours.dark)},
                     {PaletteKey{QPalette::Mid}, QColor(colours.mid)},
                     {PaletteKey{QPalette::Text}, QColor(colours.windowText)},
                     {PaletteKey{QPalette::Text, QPalette::Disabled}, QColor(colours.disabledText)},
                     {PaletteKey{QPalette::BrightText}, QColor(colours.brightText)},
                     {PaletteKey{QPalette::ButtonText}, QColor(colours.windowText)},
                     {PaletteKey{QPalette::ButtonText, QPalette::Disabled}, QColor(colours.disabledText)},
                     {PaletteKey{QPalette::Base}, QColor(colours.base)},
                     {PaletteKey{QPalette::Window}, QColor(colours.window)},
                     {PaletteKey{QPalette::Shadow}, QColor(colours.shadow)},
                     {PaletteKey{QPalette::Highlight}, QColor(colours.highlight)},
                     {PaletteKey{QPalette::Highlight, QPalette::Disabled}, QColor(colours.disabledHighlight)},
                     {PaletteKey{QPalette::HighlightedText}, QColor(colours.highlightedText)},
                     {PaletteKey{QPalette::HighlightedText, QPalette::Disabled}, QColor(colours.disabledText)},
                     {PaletteKey{QPalette::Link}, QColor(colours.link)},
                     {PaletteKey{QPalette::LinkVisited}, QColor(colours.linkVisited)},
                     {PaletteKey{QPalette::AlternateBase}, QColor(colours.alternateBase)},
                     {PaletteKey{QPalette::ToolTipBase}, QColor(colours.toolTipBase)},
                     {PaletteKey{QPalette::ToolTipText}, QColor(colours.toolTipText)},
                     {PaletteKey{QPalette::PlaceholderText}, QColor(colours.placeholderText)}};

    return theme;
}

QJsonObject colourRef(const QString& hex)
{
    return {{u"colour"_s, hex}};
}

QJsonObject roleRef(const QString& role)
{
    return {{u"role"_s, role}};
}

QJsonObject makeAppleMusicAppearance(bool dark)
{
    const QString accent           = u"#fa233b"_s;
    const QString divider          = dark ? u"#38383a"_s : u"#d8d8dc"_s;
    const QString grooveBg         = dark ? u"#48484a"_s : u"#d1d1d6"_s;
    const QString grooveFilled     = dark ? u"#b0b0b6"_s : u"#6e6e73"_s;
    const QString handleBg         = dark ? u"#e5e5ea"_s : u"#ffffff"_s;
    const QString handleBorder     = dark ? u"#5c5c60"_s : u"#c7c7cc"_s;
    const QString inputBg          = dark ? u"#1c1c1e"_s : u"#e5e5ea"_s;
    const QString inputBorder      = dark ? u"#3a3a3c"_s : u"#d1d1d6"_s;
    const QString inputHoverBorder = dark ? u"#545458"_s : u"#bcbcc2"_s;
    const QString inputFocusBg     = dark ? u"#1a1a1c"_s : u"#ffffff"_s;
    const QString thumbBg          = dark ? u"#8e8e93"_s : u"#6e6e73"_s;
    const QString thumbHoverBg     = dark ? u"#aeaeb2"_s : u"#48484a"_s;
    const QString thumbPressBg     = dark ? u"#d1d1d6"_s : u"#3a3a3c"_s;

    return {
        {u"transitionDuration"_s, 100},
        {u"layout"_s,
         QJsonObject{
             {u"horizontalSpacing"_s, 4},
             {u"verticalSpacing"_s, 4},
             {u"leftMargin"_s, 0},
             {u"topMargin"_s, 0},
             {u"rightMargin"_s, 0},
             {u"bottomMargin"_s, 0},
         }},
        {u"frame"_s,
         QJsonObject{
             {u"borderWidth"_s, 0},
             {u"radius"_s, 0},
             {u"separator"_s,
              QJsonObject{
                  {u"width"_s, 1},
                  {u"inset"_s, 0},
                  {u"colour"_s, colourRef(divider)},
                  {u"opacity"_s, 100},
              }},
         }},
        {u"splitter"_s,
         QJsonObject{
             {u"width"_s, 1},
             {u"backgroundRadius"_s, 0},
             {u"grip"_s,
              QJsonObject{
                  {u"length"_s, 0},
                  {u"thickness"_s, 0},
                  {u"margin"_s, 0},
                  {u"cornerRadius"_s, 0},
              }},
             {u"normal"_s,
              QJsonObject{
                  {u"backgroundColour"_s, colourRef(divider)},
                  {u"backgroundOpacity"_s, 100},
                  {u"gripOpacity"_s, 0},
              }},
             {u"hovered"_s,
              QJsonObject{
                  {u"backgroundColour"_s, colourRef(accent)},
                  {u"backgroundOpacity"_s, 75},
                  {u"gripOpacity"_s, 0},
              }},
             {u"pressed"_s,
              QJsonObject{
                  {u"backgroundColour"_s, colourRef(accent)},
                  {u"backgroundOpacity"_s, 100},
                  {u"gripOpacity"_s, 0},
              }},
         }},
        {u"header"_s,
         QJsonObject{
             {u"horizontalPadding"_s, 8},
             {u"verticalPadding"_s, 5},
             {u"minimumThickness"_s, 24},
             {u"emptyColour"_s, roleRef(u"Base"_s)},
             {u"normal"_s,
              QJsonObject{
                  {u"backgroundColour"_s, roleRef(u"Base"_s)},
                  {u"backgroundOpacity"_s, 100},
                  {u"foregroundColour"_s, roleRef(u"PlaceholderText"_s)},
              }},
             {u"hovered"_s,
              QJsonObject{
                  {u"backgroundColour"_s, roleRef(u"Base"_s)},
                  {u"tintColour"_s, roleRef(u"Midlight"_s)},
                  {u"tintOpacity"_s, 35},
                  {u"foregroundColour"_s, roleRef(u"WindowText"_s)},
              }},
             {u"sorted"_s,
              QJsonObject{
                  {u"backgroundColour"_s, roleRef(u"Base"_s)},
                  {u"foregroundColour"_s, roleRef(u"WindowText"_s)},
              }},
             {u"border"_s,
              QJsonObject{
                  {u"width"_s, 1},
                  {u"colour"_s, colourRef(divider)},
                  {u"opacity"_s, 100},
                  {u"shadingOpacity"_s, 0},
              }},
             {u"separator"_s,
              QJsonObject{
                  {u"width"_s, 1},
                  {u"inset"_s, 5},
                  {u"colour"_s, colourRef(divider)},
                  {u"opacity"_s, 70},
              }},
         }},
        {u"itemView"_s,
         QJsonObject{
             {u"verticalPadding"_s, 4},
             {u"textPadding"_s, 8},
             {u"treeTextPadding"_s, 6},
             {u"horizontalInset"_s, 6},
             {u"verticalInset"_s, 1},
             {u"radius"_s, 6},
             {u"normal"_s,
              QJsonObject{
                  {u"backgroundColour"_s, roleRef(u"Base"_s)},
                  {u"backgroundOpacity"_s, 0},
                  {u"borderWidth"_s, 0},
              }},
             {u"alternate"_s,
              QJsonObject{
                  {u"backgroundColour"_s, roleRef(u"AlternateBase"_s)},
                  {u"backgroundOpacity"_s, 100},
                  {u"borderWidth"_s, 0},
              }},
             {u"hovered"_s,
              QJsonObject{
                  {u"backgroundColour"_s, roleRef(u"Midlight"_s)},
                  {u"backgroundOpacity"_s, dark ? 45 : 55},
                  {u"borderWidth"_s, 0},
              }},
             {u"selected"_s,
              QJsonObject{
                  {u"backgroundColour"_s, roleRef(u"Highlight"_s)},
                  {u"backgroundOpacity"_s, 100},
                  {u"borderWidth"_s, 0},
              }},
             {u"selectedHovered"_s,
              QJsonObject{
                  {u"backgroundColour"_s, roleRef(u"Highlight"_s)},
                  {u"backgroundOpacity"_s, 100},
                  {u"backgroundLightness"_s, dark ? 110 : 94},
                  {u"borderWidth"_s, 0},
              }},
             {u"focus"_s,
              QJsonObject{
                  {u"width"_s, 0},
                  {u"keyboardOnly"_s, true},
              }},
         }},
        {u"slider"_s,
         QJsonObject{
             {u"handleExtent"_s, 12},
             {u"groove"_s,
              QJsonObject{
                  {u"normal"_s,
                   QJsonObject{
                       {u"thickness"_s, 4},
                       {u"radius"_s, 2},
                       {u"borderWidth"_s, 0},
                       {u"reliefOpacity"_s, 0},
                       {u"backgroundColour"_s, colourRef(grooveBg)},
                       {u"filledColour"_s, colourRef(grooveFilled)},
                   }},
                  {u"hovered"_s,
                   QJsonObject{
                       {u"filledColour"_s, colourRef(accent)},
                   }},
                  {u"pressed"_s,
                   QJsonObject{
                       {u"filledColour"_s, colourRef(accent)},
                   }},
              }},
             {u"normal"_s,
              QJsonObject{
                  {u"inset"_s, 3},
                  {u"borderWidth"_s, 0},
                  {u"cornerRadius"_s, 100},
                  {u"backgroundColour"_s, colourRef(handleBg)},
              }},
             {u"hovered"_s,
              QJsonObject{
                  {u"inset"_s, 2},
                  {u"borderWidth"_s, 1},
                  {u"cornerRadius"_s, 100},
                  {u"backgroundColour"_s, colourRef(u"#ffffff"_s)},
                  {u"borderColour"_s, colourRef(handleBorder)},
              }},
             {u"pressed"_s,
              QJsonObject{
                  {u"inset"_s, 2},
                  {u"borderWidth"_s, 1},
                  {u"cornerRadius"_s, 100},
                  {u"backgroundColour"_s, colourRef(accent)},
                  {u"borderColour"_s, colourRef(accent)},
              }},
         }},
        {u"lineEdit"_s,
         QJsonObject{
             {u"minimumHeight"_s, 28},
             {u"horizontalPadding"_s, 10},
             {u"verticalPadding"_s, 4},
             {u"radius"_s, 7},
             {u"normal"_s,
              QJsonObject{
                  {u"backgroundVisible"_s, true},
                  {u"borderWidth"_s, 1},
                  {u"backgroundColour"_s, colourRef(inputBg)},
                  {u"borderColour"_s, colourRef(inputBorder)},
              }},
             {u"hovered"_s,
              QJsonObject{
                  {u"borderColour"_s, colourRef(inputHoverBorder)},
              }},
             {u"focused"_s,
              QJsonObject{
                  {u"borderWidth"_s, 1},
                  {u"backgroundColour"_s, colourRef(inputFocusBg)},
                  {u"borderColour"_s, colourRef(accent)},
              }},
         }},
        {u"toolButton"_s,
         QJsonObject{
             {u"radius"_s, 6},
             {u"flatBackground"_s, true},
             {u"flatBorder"_s, true},
             {u"normal"_s,
              QJsonObject{
                  {u"backgroundVisible"_s, false},
                  {u"borderVisible"_s, false},
              }},
             {u"hovered"_s,
              QJsonObject{
                  {u"backgroundVisible"_s, true},
                  {u"borderVisible"_s, false},
                  {u"backgroundColour"_s, roleRef(u"Midlight"_s)},
              }},
             {u"pressed"_s,
              QJsonObject{
                  {u"backgroundVisible"_s, true},
                  {u"borderVisible"_s, false},
                  {u"backgroundColour"_s, roleRef(u"Light"_s)},
              }},
             {u"checked"_s,
              QJsonObject{
                  {u"backgroundVisible"_s, false},
                  {u"borderVisible"_s, false},
                  {u"tintIcon"_s, true},
                  {u"iconColour"_s, colourRef(accent)},
              }},
         }},
        {u"scrollBar"_s,
         QJsonObject{
             {u"width"_s, 10},
             {u"minimumThumbLength"_s, 28},
             {u"track"_s,
              QJsonObject{
                  {u"normal"_s, QJsonObject{{u"visible"_s, false}}},
                  {u"hovered"_s, QJsonObject{{u"visible"_s, false}}},
                  {u"pressed"_s, QJsonObject{{u"visible"_s, false}}},
              }},
             {u"normal"_s,
              QJsonObject{
                  {u"sideInset"_s, 2},
                  {u"endInset"_s, 2},
                  {u"cornerRadius"_s, 100},
                  {u"opacity"_s, 45},
                  {u"borderWidth"_s, 0},
                  {u"backgroundColour"_s, colourRef(thumbBg)},
              }},
             {u"hovered"_s,
              QJsonObject{
                  {u"sideInset"_s, 2},
                  {u"endInset"_s, 2},
                  {u"cornerRadius"_s, 100},
                  {u"opacity"_s, 75},
                  {u"borderWidth"_s, 0},
                  {u"backgroundColour"_s, colourRef(thumbHoverBg)},
              }},
             {u"pressed"_s,
              QJsonObject{
                  {u"sideInset"_s, 2},
                  {u"endInset"_s, 2},
                  {u"cornerRadius"_s, 100},
                  {u"opacity"_s, 90},
                  {u"borderWidth"_s, 0},
                  {u"backgroundColour"_s, colourRef(thumbPressBg)},
              }},
             {u"autoHide"_s,
              QJsonObject{
                  {u"enabled"_s, true},
                  {u"hideDelay"_s, 900},
                  {u"fadeDuration"_s, 200},
              }},
         }},
        {u"widgets"_s,
         QJsonObject{
             {u"Playlist"_s,
              QJsonObject{
                  {u"itemView"_s,
                   QJsonObject{
                       {u"verticalPadding"_s, 4},
                       {u"horizontalInset"_s, 0},
                       {u"verticalInset"_s, 0},
                       {u"radius"_s, 0},
                   }},
              }},
         }},
    };
}
} // namespace

ThemeRegistry::ThemeRegistry(SettingsManager* settings, QObject* parent)
    : ItemRegistry{u"Theme/SavedThemes"_s, settings, parent}
{
    loadItems();
}

std::map<QString, ThemeRegistry::FontEntry> ThemeRegistry::fontEntries() const
{
    return m_fontEntries;
}

void ThemeRegistry::registerFontEntry(const QString& title, const QString& className, const QString& parentClassName)
{
    m_fontEntries.try_emplace(className, FontEntry{.title = title, .parentClassName = parentClassName});
}

QFont ThemeRegistry::defaultFont(const QString& className, const QFont& systemFont)
{
    // Handle migration of default Script Editor font
    if(className == u"Fooyin::ScriptEditorTextEdit"_s) {
        auto font = QFontDatabase::systemFont(QFontDatabase::FixedFont);
        if(font.pointSize() <= 0) {
            font.setPointSize(systemFont.pointSize());
        }
        return font;
    }

    return systemFont;
}

QFont ThemeRegistry::resolveFont(const QString& className, const FyTheme& theme, const QFont& systemFont) const
{
    const auto defaultFont = theme.fonts.value(QString{}, systemFont);
    auto font{defaultFont};
    auto currentClass{className};

    for(size_t depth{0}; depth <= m_fontEntries.size(); ++depth) {
        const auto override = theme.fonts.constFind(currentClass);
        if(override != theme.fonts.cend()) {
            font = override.value();
            break;
        }

        const auto entry = m_fontEntries.find(currentClass);
        if(entry == m_fontEntries.end() || entry->second.parentClassName.isEmpty()) {
            font = ThemeRegistry::defaultFont(currentClass, defaultFont);
            break;
        }
        currentClass = entry->second.parentClassName;
    }

    return font;
}

void ThemeRegistry::loadDefaults()
{
    addDefaultItem(makeTheme(u"Classic Dark"_s, 0, 0,
                             {.windowText        = 0xe6e8eb,
                              .disabledText      = 0x72777f,
                              .button            = 0x24272c,
                              .light             = 0x4a515b,
                              .midlight          = 0x373d45,
                              .dark              = 0x14171b,
                              .mid               = 0x1d2126,
                              .base              = 0x171a1f,
                              .window            = 0x20242a,
                              .shadow            = 0x080a0d,
                              .highlight         = 0x276c9e,
                              .disabledHighlight = 0x343941,
                              .highlightedText   = 0xffffff,
                              .link              = 0x4aa3df,
                              .linkVisited       = 0x9c78d8,
                              .alternateBase     = 0x262b32,
                              .toolTipBase       = 0xf3f5f7,
                              .toolTipText       = 0x20242a,
                              .placeholderText   = 0x7b828c}));

    addDefaultItem(makeTheme(u"Black"_s, 5, 1,
                             {.windowText        = 0xffffff,
                              .disabledText      = 0x707070,
                              .button            = 0x000000,
                              .light             = 0x303030,
                              .midlight          = 0x202020,
                              .dark              = 0x000000,
                              .mid               = 0x101010,
                              .base              = 0x000000,
                              .window            = 0x000000,
                              .shadow            = 0x000000,
                              .highlight         = 0x0050a4,
                              .disabledHighlight = 0x303030,
                              .highlightedText   = 0xffffff,
                              .link              = 0x3297ff,
                              .linkVisited       = 0x9b6dff,
                              .alternateBase     = 0x090909,
                              .toolTipBase       = 0xffffff,
                              .toolTipText       = 0x000000,
                              .placeholderText   = 0x707070}));

    addDefaultItem(makeTheme(u"Twilight"_s, 1, 2,
                             {.windowText        = 0xe7edf4,
                              .disabledText      = 0x7c8793,
                              .button            = 0x29313d,
                              .light             = 0x536170,
                              .midlight          = 0x3f4a57,
                              .dark              = 0x141a22,
                              .mid               = 0x202834,
                              .base              = 0x1b222c,
                              .window            = 0x242c37,
                              .shadow            = 0x0b0f14,
                              .highlight         = 0x3d7a9f,
                              .disabledHighlight = 0x48505a,
                              .highlightedText   = 0xffffff,
                              .link              = 0x67b7dc,
                              .linkVisited       = 0xb28adf,
                              .alternateBase     = 0x303946,
                              .toolTipBase       = 0xf2f5f8,
                              .toolTipText       = 0x242c37,
                              .placeholderText   = 0x87929e}));

    addDefaultItem(makeTheme(u"Midnight Green"_s, 2, 3,
                             {.windowText        = 0xe5eee9,
                              .disabledText      = 0x7d8c84,
                              .button            = 0x26332d,
                              .light             = 0x53665d,
                              .midlight          = 0x405149,
                              .dark              = 0x131d18,
                              .mid               = 0x1e2924,
                              .base              = 0x19231e,
                              .window            = 0x223029,
                              .shadow            = 0x0a100d,
                              .highlight         = 0x2f7f63,
                              .disabledHighlight = 0x46524b,
                              .highlightedText   = 0xffffff,
                              .link              = 0x56c08f,
                              .linkVisited       = 0x98a6d8,
                              .alternateBase     = 0x2c3a33,
                              .toolTipBase       = 0xf1f6f3,
                              .toolTipText       = 0x223029,
                              .placeholderText   = 0x84938b}));

    addDefaultItem(makeTheme(u"Graphite Light"_s, 3, 4,
                             {.windowText        = 0x20242a,
                              .disabledText      = 0x8b929a,
                              .button            = 0xe2e5e9,
                              .light             = 0xffffff,
                              .midlight          = 0xf1f3f5,
                              .dark              = 0xaeb5bd,
                              .mid               = 0xc8cdd3,
                              .base              = 0xf8f9fb,
                              .window            = 0xe8ebef,
                              .shadow            = 0x7a828c,
                              .highlight         = 0x2f6f9f,
                              .disabledHighlight = 0xc8cdd3,
                              .highlightedText   = 0xffffff,
                              .link              = 0x1d6f9f,
                              .linkVisited       = 0x735aa6,
                              .alternateBase     = 0xeef1f4,
                              .toolTipBase       = 0x20242a,
                              .toolTipText       = 0xf8f9fb,
                              .placeholderText   = 0x7b838d}));

    addDefaultItem(makeTheme(u"Solar Light"_s, 4, 5,
                             {.windowText        = 0x2c2a24,
                              .disabledText      = 0x948d7d,
                              .button            = 0xe6dfcf,
                              .light             = 0xfffbef,
                              .midlight          = 0xf2ead8,
                              .dark              = 0xb9ae98,
                              .mid               = 0xd0c6b2,
                              .base              = 0xfffcf4,
                              .window            = 0xeee7d7,
                              .shadow            = 0x827867,
                              .highlight         = 0xb5692f,
                              .disabledHighlight = 0xd2c9b8,
                              .highlightedText   = 0xffffff,
                              .link              = 0x1d6f83,
                              .linkVisited       = 0x7b5da6,
                              .alternateBase     = 0xf5efdf,
                              .toolTipBase       = 0x2c2a24,
                              .toolTipText       = 0xfffcf4,
                              .placeholderText   = 0x8b846f}));

    addDefaultItem(makeTheme(u"Nord"_s, 6, 6,
                             {.windowText        = 0xd8dee9,
                              .disabledText      = 0x7f8999,
                              .button            = 0x3b4252,
                              .light             = 0x5e81ac,
                              .midlight          = 0x4c566a,
                              .dark              = 0x2e3440,
                              .mid               = 0x343b49,
                              .base              = 0x2e3440,
                              .window            = 0x3b4252,
                              .shadow            = 0x1f2430,
                              .highlight         = 0x5e81ac,
                              .disabledHighlight = 0x4c566a,
                              .highlightedText   = 0xeceff4,
                              .link              = 0x88c0d0,
                              .linkVisited       = 0xb48ead,
                              .alternateBase     = 0x434c5e,
                              .toolTipBase       = 0xeceff4,
                              .toolTipText       = 0x2e3440,
                              .placeholderText   = 0x8b96a9}));

    addDefaultItem(makeTheme(u"Dracula"_s, 7, 7,
                             {.windowText        = 0xf8f8f2,
                              .disabledText      = 0x8b8b8b,
                              .button            = 0x343746,
                              .light             = 0x6272a4,
                              .midlight          = 0x44475a,
                              .dark              = 0x1e2029,
                              .mid               = 0x282a36,
                              .base              = 0x282a36,
                              .window            = 0x343746,
                              .shadow            = 0x191a21,
                              .highlight         = 0xbd93f9,
                              .disabledHighlight = 0x4b4d5f,
                              .highlightedText   = 0x282a36,
                              .link              = 0x8be9fd,
                              .linkVisited       = 0xff79c6,
                              .alternateBase     = 0x3a3d4f,
                              .toolTipBase       = 0xf8f8f2,
                              .toolTipText       = 0x282a36,
                              .placeholderText   = 0x9a9a9a}));

    addDefaultItem(makeTheme(u"Gruvbox Dark"_s, 8, 8,
                             {.windowText        = 0xebdbb2,
                              .disabledText      = 0x928374,
                              .button            = 0x3c3836,
                              .light             = 0x665c54,
                              .midlight          = 0x504945,
                              .dark              = 0x1d2021,
                              .mid               = 0x282828,
                              .base              = 0x282828,
                              .window            = 0x32302f,
                              .shadow            = 0x1d2021,
                              .highlight         = 0xb57614,
                              .disabledHighlight = 0x504945,
                              .highlightedText   = 0xfbf1c7,
                              .link              = 0x83a598,
                              .linkVisited       = 0xd3869b,
                              .alternateBase     = 0x3c3836,
                              .toolTipBase       = 0xfbf1c7,
                              .toolTipText       = 0x282828,
                              .placeholderText   = 0x928374}));

    addDefaultItem(makeTheme(u"Solarized Dark"_s, 9, 9,
                             {.windowText        = 0x93a1a1,
                              .disabledText      = 0x586e75,
                              .button            = 0x073642,
                              .light             = 0x586e75,
                              .midlight          = 0x28515b,
                              .dark              = 0x002b36,
                              .mid               = 0x073642,
                              .base              = 0x002b36,
                              .window            = 0x073642,
                              .shadow            = 0x001f27,
                              .highlight         = 0x268bd2,
                              .disabledHighlight = 0x586e75,
                              .highlightedText   = 0xfdf6e3,
                              .link              = 0x2aa198,
                              .linkVisited       = 0x6c71c4,
                              .alternateBase     = 0x0c3f4c,
                              .toolTipBase       = 0xfdf6e3,
                              .toolTipText       = 0x002b36,
                              .placeholderText   = 0x657b83}));

    addDefaultItem(makeTheme(u"Catppuccin Mocha"_s, 10, 10,
                             {.windowText        = 0xcdd6f4,
                              .disabledText      = 0x7f849c,
                              .button            = 0x313244,
                              .light             = 0x585b70,
                              .midlight          = 0x45475a,
                              .dark              = 0x11111b,
                              .mid               = 0x1e1e2e,
                              .base              = 0x1e1e2e,
                              .window            = 0x181825,
                              .shadow            = 0x0b0b12,
                              .highlight         = 0x89b4fa,
                              .disabledHighlight = 0x45475a,
                              .highlightedText   = 0x1e1e2e,
                              .link              = 0x89dceb,
                              .linkVisited       = 0xcba6f7,
                              .alternateBase     = 0x313244,
                              .toolTipBase       = 0xcdd6f4,
                              .toolTipText       = 0x1e1e2e,
                              .placeholderText   = 0x7f849c}));

    auto appleMusicDark       = makeTheme(u"Apple Music Dark"_s, 11, 11,
                                          {.windowText        = 0xebebf0,
                                           .disabledText      = 0x7c7c82,
                                           .button            = 0x323234,
                                           .light             = 0x48484a,
                                           .midlight          = 0x3a3a3c,
                                           .dark              = 0x161617,
                                           .mid               = 0x2c2c2e,
                                           .base              = 0x1e1e1e,
                                           .window            = 0x252526,
                                           .shadow            = 0x0c0c0d,
                                           .highlight         = 0xd9263c,
                                           .disabledHighlight = 0x3a3a3c,
                                           .highlightedText   = 0xffffff,
                                           .link              = 0xfa233b,
                                           .linkVisited       = 0xff6482,
                                           .alternateBase     = 0x252525,
                                           .toolTipBase       = 0x2c2c2e,
                                           .toolTipText       = 0xf5f5f7,
                                           .placeholderText   = 0x8e8e93,
                                           .brightText        = 0xfa233b});
    appleMusicDark.appearance = makeAppleMusicAppearance(true);
    addDefaultItem(appleMusicDark);

    auto appleMusicLight       = makeTheme(u"Apple Music Light"_s, 12, 12,
                                           {.windowText        = 0x1d1d1f,
                                            .disabledText      = 0x98989d,
                                            .button            = 0xe8e8ed,
                                            .light             = 0xffffff,
                                            .midlight          = 0xefeff4,
                                            .dark              = 0xc7c7cc,
                                            .mid               = 0xdcdce0,
                                            .base              = 0xffffff,
                                            .window            = 0xf2f2f7,
                                            .shadow            = 0xaeaeb2,
                                            .highlight         = 0xfa233b,
                                            .disabledHighlight = 0xd1d1d6,
                                            .highlightedText   = 0xffffff,
                                            .link              = 0xd60017,
                                            .linkVisited       = 0xfa233b,
                                            .alternateBase     = 0xf7f7f8,
                                            .toolTipBase       = 0x1d1d1f,
                                            .toolTipText       = 0xffffff,
                                            .placeholderText   = 0x86868b,
                                            .brightText        = 0xfa233b});
    appleMusicLight.appearance = makeAppleMusicAppearance(false);
    addDefaultItem(appleMusicLight);
}
} // namespace Fooyin

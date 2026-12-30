// The original menus: a page (a part of the screen the game draws itself inside a window). [show]
#pragma once
#include "../lang.h"

// Base of every page, 0x18 bytes, then the page's own fields. A static object per page of the menus, set up by a <Name>StaticInit when the
// program starts and never freed; placed in a window by a "custom" widget, which hands on what happens to it. A page's own fields begin
// at +0x18 and are described at the page.
namespace decomp_lang::page {
inline I32 left(int32_t self) { return i32(self); }            // copied from its widget
inline I32 top(int32_t self) { return i32(self + 4); }
inline I32 width(int32_t self) { return i32(self + 8); }
inline I32 height(int32_t self) { return i32(self + 0xC); }
inline I32 holder(int32_t self) { return i32(self + 0x10); }   // [pointer] that widget; 0 = not in a window
inline I32 kind(int32_t self) { return i32(self + 0x14); }     // [pointer] methods
}  // namespace decomp_lang::page

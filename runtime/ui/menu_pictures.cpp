// menu_pictures.cpp - see menu_pictures.h. EOD_MENU_PICTURES is the folder (CMakeLists.txt).
#include "menu_pictures.h"

#define TEXT_(x) #x
#define TEXT(x) TEXT_(x)
#define LABEL(name) TEXT(__USER_LABEL_PREFIX__) "eod_menu_picture_" #name
#if defined(__APPLE__)
#define DATA ".const_data\n"
#define BACK ".text\n"
#elif defined(_WIN32)
#define DATA ".section .rdata,\"dr\"\n"
#define BACK ".text\n"
#else
#define DATA ".section .rodata\n"
#define BACK ".text\n"
#endif

#define PICTURES(X) \
    X(Anoka) X(Ashland) X(Baxter) X(Dennison) X(Dundas) X(Eagan) X(Gilroy) X(Hampton) X(Hastings) X(Home) X(Kenyon) X(Mankato) X(Welch) X(Woodly) \
    X(editor) X(garage) X(multi) X(settings)

#define EMBED(name) \
    __asm__(DATA ".balign 16\n.globl " LABEL(name) "\n" LABEL(name) ":\n.incbin \"" EOD_MENU_PICTURES "/" #name ".jpg\"\n" \
            ".globl " LABEL(name) "_end\n" LABEL(name) "_end:\n.byte 0\n" BACK); \
    extern "C" const uint8_t eod_menu_picture_##name[], eod_menu_picture_##name##_end[];
PICTURES(EMBED)

namespace menu_pictures {
std::span<const uint8_t> find(std::string_view name) {
#define TRY(n) if (name == #n) return {eod_menu_picture_##n, eod_menu_picture_##n##_end};
    PICTURES(TRY)
    return {};
}
}  // namespace menu_pictures

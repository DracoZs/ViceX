// The Script Hook V functions ViceX uses, by the names ScriptHookV.dll
// exports them under. Script Hook V is built with MSVC and its functions are
// C++, so their export names are decorated with their parameter types. These
// are the names MSVC gives the declarations in Script Hook V's SDK (main.h);
// tests/shv_exports_test.cpp checks that with MSVC on every CI run.
#pragma once

namespace vicex::gtav::shv {

enum class Fn {
    CreateTexture,
    DrawTexture,
    KeyboardHandlerRegister,
    KeyboardHandlerUnregister,
    ScriptWait,
    ScriptRegister,
    ScriptUnregister,
    NativeInit,
    NativePush64,
    NativeCall,
    Count,
};

struct Export {
    Fn fn;
    const char* sdkName;  // as declared in main.h
    const char* name;     // as exported by ScriptHookV.dll
};

inline constexpr Export kExports[] = {
    {Fn::CreateTexture, "createTexture", "?createTexture@@YAHPEBD@Z"},
    {Fn::DrawTexture, "drawTexture", "?drawTexture@@YAXHHHHMMMMMMMMMMMM@Z"},
    {Fn::KeyboardHandlerRegister, "keyboardHandlerRegister", "?keyboardHandlerRegister@@YAXP6AXKGEHHHH@Z@Z"},
    {Fn::KeyboardHandlerUnregister, "keyboardHandlerUnregister", "?keyboardHandlerUnregister@@YAXP6AXKGEHHHH@Z@Z"},
    {Fn::ScriptWait, "scriptWait", "?scriptWait@@YAXK@Z"},
    {Fn::ScriptRegister, "scriptRegister", "?scriptRegister@@YAXPEAUHINSTANCE__@@P6AXXZ@Z"},
    {Fn::ScriptUnregister, "scriptUnregister", "?scriptUnregister@@YAXPEAUHINSTANCE__@@@Z"},
    {Fn::NativeInit, "nativeInit", "?nativeInit@@YAX_K@Z"},
    {Fn::NativePush64, "nativePush64", "?nativePush64@@YAX_K@Z"},
    {Fn::NativeCall, "nativeCall", "?nativeCall@@YAPEA_KXZ"},
};

static_assert(sizeof(kExports) / sizeof(kExports[0]) == static_cast<int>(Fn::Count),
              "one export per function");

}  // namespace vicex::gtav::shv

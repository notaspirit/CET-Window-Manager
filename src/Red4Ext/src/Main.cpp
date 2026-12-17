#include <RED4ext/RED4ext.hpp>
#include <iostream>
#include <string>
#include <fstream>
#include <filesystem>

const RED4ext::v1::Sdk* RSdk;
RED4ext::v1::PluginHandle PHandle;

size_t WriteToString(void* contents, size_t size, size_t nmemb, std::string* output) {
    size_t totalSize = size * nmemb;
    output->append(static_cast<char*>(contents), totalSize);
    return totalSize;
}


std::filesystem::path GetExeDir()
{
    wchar_t buffer[MAX_PATH + 1];

    DWORD len = GetModuleFileNameW(nullptr, buffer, MAX_PATH);
    if (len == ERROR_INSUFFICIENT_BUFFER)
        throw ERROR_INSUFFICIENT_BUFFER;

    return std::filesystem::path(buffer).parent_path();
}

void GetWindowLayout(RED4ext::IScriptable* aContext, RED4ext::CStackFrame* aFrame, RED4ext::CString* aOut,
               const RED4ext::rtti::IType* aResultType)
{
    aFrame->code++;
    std::string layoutIniPath;
    try
    {
        layoutIniPath = GetExeDir().string() + R"(\plugins\cyber_engine_tweaks\layout.ini)";
    }
    catch (const std::exception& e)
    {
        RSdk->logger->Error(PHandle, "Failed to get Executable Path. Cannot read window layout.");
        *aOut = RED4ext::CString("");
        return;
    }
    

    std::ifstream file(layoutIniPath);
    std::string content;
    std::string line;
    
    if (file)
    {
        while (std::getline(file, line))
        {
            content += line + "\n";
        }
    }

    if (aOut)
    {
        *aOut = RED4ext::CString(content);
    }
}

struct RedCetWM : RED4ext::IScriptable
{
    RED4ext::CClass* GetNativeType();
};

RED4ext::TTypedClass<RedCetWM> customControllerClass("RedCetWM");

RED4ext::CClass* RedCetWM::GetNativeType()
{
    return &customControllerClass;
}

RED4EXT_C_EXPORT void RED4EXT_CALL RegisterTypes()
{
    RED4ext::CNamePool::Add("RedCetWM");

    customControllerClass.flags = {.isNative = true};
    RED4ext::CRTTISystem::Get()->RegisterType(&customControllerClass);
}

RED4EXT_C_EXPORT void RED4EXT_CALL PostRegisterTypes()
{
    auto rtti = RED4ext::CRTTISystem::Get();
    auto scriptable = rtti->GetClass("IScriptable");
    customControllerClass.parent = scriptable;

    auto getWindowLayout =
        RED4ext::CClassStaticFunction::Create(&customControllerClass, "GetWindowLayout", "GetWindowLayout",
                                              &GetWindowLayout,
                                                                {.isNative = true, .isStatic = true});
    getWindowLayout->SetReturnType("String");
    customControllerClass.RegisterFunction(getWindowLayout);
}

RED4EXT_C_EXPORT bool RED4EXT_CALL Main(RED4ext::v1::PluginHandle aHandle, RED4ext::v1::EMainReason aReason,
                                        const RED4ext::v1::Sdk* aSdk)
{
    switch (aReason)
    {
    case RED4ext::v1::EMainReason::Load:
    {
        RSdk = aSdk;
        PHandle = aHandle;

        RED4ext::CRTTISystem::Get()->AddRegisterCallback(RegisterTypes);
        RED4ext::CRTTISystem::Get()->AddPostRegisterCallback(PostRegisterTypes);

        break;
    }
    case RED4ext::v1::EMainReason::Unload:
    {
        /*
         * Here you can free resources you allocated during initalization or during the time your plugin was executed.
         */
        break;
    }
    }

    /*
     * For more information about this function see https://docs.red4ext.com/mod-developers/creating-a-plugin#main.
     */

    return true;
}

RED4EXT_C_EXPORT void RED4EXT_CALL Query(RED4ext::v1::PluginInfo* aInfo)
{
    /*
     * This function supply the necessary information about your plugin, like name, version, support runtime and SDK. DO
     * NOT do anything here yet!
     *
     * You MUST have this function!
     *
     * Make sure to fill all of the fields here in order to load your plugin correctly.
     *
     * Runtime version is the game's version, it is best to let it set to "RED4EXT_RUNTIME_LATEST" if you want to target
     * the latest game's version that the SDK defined, if the runtime version specified here and the game's version do
     * not match, your plugin will not be loaded. If you want to use RED4ext only as a loader and you do not care about
     * game's version use "RED4EXT_RUNTIME_INDEPENDENT".
     *
     * For more information about this function see https://docs.red4ext.com/mod-developers/creating-a-plugin#query.
     */

    aInfo->name = L"RedCetWM";
    aInfo->author = L"sprt_";
    aInfo->version = RED4EXT_V1_SEMVER(2, 1, 3);
    aInfo->runtime = RED4EXT_V1_RUNTIME_VERSION_INDEPENDENT;
    aInfo->sdk = RED4EXT_V1_SDK_VERSION_CURRENT;
}

RED4EXT_C_EXPORT uint32_t RED4EXT_CALL Supports()
{
    /*
     * This functions returns only what API version is support by your plugins.
     * You MUST have this function!
     *
     * For more information about this function see https://docs.red4ext.com/mod-developers/creating-a-plugin#supports.
     */
    return RED4EXT_API_VERSION_1;
}

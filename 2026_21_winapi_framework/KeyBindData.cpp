#include "pch.h"
#include "KeyBindData.h"

KeyBindData::KeyBindData(wstring buffer)
{
    if (buffer == L"")
        return;
    std::wistringstream in(buffer);
    int action = 0, key = 0;
    while (in >> action >> key)        
        m_bindKeyMap[(Action)action] = (Key)key;
}

wstring KeyBindData::Serialize()
{
    wstring str = L"";
    for (const auto& [action, key] : m_bindKeyMap)
        str += std::format(L"{0} {1}\n", (int)action, (int)key);
    return str;
}

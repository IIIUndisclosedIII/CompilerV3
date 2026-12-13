#include "Tokens.h"
#include "TokenStructures.h"
#include "Precedences.h"
#include <iostream>
#include <functional>
#include <filesystem>
#include <thread>
#include <iostream>
#include <fstream>
#include <ostream>
#include <string>
#include "ContextFreeSemantics.h"
#include "Errors.h"

namespace fs = std::filesystem;


void watchFile(const fs::path& path,std::function<void()> onChange)
{
    auto lastWrite = fs::last_write_time(path);

    while (true)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(200));

        std::error_code ec;
        auto current = fs::last_write_time(path, ec);

        if (ec)
            continue;

        if (current != lastWrite)
        {
            lastWrite = current;
            onChange();
        }
    }
}

int main()
{
	static constexpr auto PATH = R"(C:\Users\HP\Desktop\testing\test.trck)";
	static constexpr auto TokenPATH = R"(C:\Users\HP\Desktop\testing\tokens.out)";
	static constexpr auto StructuresPath = R"(C:\Users\HP\Desktop\testing\structures.out)";
	static constexpr auto HierarchyPath = R"(C:\Users\HP\Desktop\testing\hierarchy.out)";
	static constexpr auto SemanticsPath = R"(C:\Users\HP\Desktop\testing\semantics.out)";
	static constexpr auto LogPath = R"(C:\Users\HP\Desktop\testing\log.out)";
	static constexpr auto TokenHighlightPath = R"(C:\Users\HP\Desktop\testing\tklights.out)";
    
    watchFile(PATH, [&]
        {
            Out::GetStandardOut().Clear();

            std::ifstream file(PATH, std::ios::binary);
            const auto fileContent = std::wstring(std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>());

            auto resultString = Tokens::ToString(fileContent);
            std::wofstream tokenfile(TokenPATH, std::ios::binary);
            tokenfile.write(resultString.data(), resultString.size());

            auto tklights = Tokens::ToJsonHighlights(Tokens::TokenizeImmediate(fileContent));
            std::wofstream tklightfile(TokenHighlightPath, std::ios::binary);
            tklightfile.write(tklights.data(), tklights.size());

            const auto structured = Structures::ParseToString(fileContent);
            std::wofstream structuresfile(StructuresPath, std::ios::binary);
            structuresfile.write(structured.data(), structured.size());         

            const auto hierch = Precedences::BuildHierarchy(fileContent).ToString();
            std::wofstream hierchfile(HierarchyPath, std::ios::binary);
            hierchfile.write(hierch.data(), hierch.size());         

            const auto semantics = nsContextFree::Semantics::BuildSemantics(fileContent).ToString();
            std::wofstream semanticFile(SemanticsPath, std::ios::binary);
            semanticFile.write(semantics.data(), semantics.size());         
            
            const auto logs = Out::GetStandardOut().AsOutputLog();
            std::wofstream logFile(LogPath, std::ios::binary);
            logFile.write(logs.data(), logs.size());

          });

}

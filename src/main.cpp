#include <filesystem>
#include <fstream>
#include <ios>

#include <iostream>

#include "Engine/LuauEngine.hpp"
// #include "Engine/WASMEngine.hpp"

std::string getFileContent(std::filesystem::path scriptPath)
{
    std::ifstream file(scriptPath, std::ios::in | std::ios::binary);
    if (!file)
    {
        std::cerr << "Could not open script file: " << scriptPath << "\n";
        return "";
    }

    std::string scriptContent(
        (std::istreambuf_iterator<char>(file)),
        std::istreambuf_iterator<char>()
    );
    file.close();

    return scriptContent;
}

std::string compile(std::filesystem::path scriptPath)
{
    Luau::CompileOptions options;
    options.optimizationLevel = 2;
    options.typeInfoLevel = 1;

    std::string bytecode = LuauEngine::GetInstance().CompileScript(scriptPath.generic_string(), options);

    return bytecode;
}

void help()
{
    std::cout << std::endl;
    std::cout << "mel run <directory/mpa_file?>    -> Runs a Mel project archive/Project directory. If no project is specified, uses the current directory." << std::endl;
    std::cout << "mel export <project_directory?>  -> Exports a project directory to a Mel project archive. If no directory is specified, uses the current directory." << std::endl;
    std::cout << "mel init <directory?>            -> Sets up a basic Mel project structure." << std::endl;
    std::cout << std::endl;
}

int main(int argc, char* argv[])
{
    if (!argv[1])
    {
        help();
        return 0;
    }

    std::filesystem::path currentDir = std::filesystem::current_path();

    if (std::string(argv[1]) == "help")
    {
        help();
        return 0;
    }

    std::filesystem::path targetDir = argv[2];

    if (std::string(argv[1]) == "init")
    {
        std::filesystem::path target = argv[2] ? targetDir : currentDir;
        if (!std::filesystem::exists(target))
        {
            std::filesystem::create_directory(target);
        }

        if (!std::filesystem::is_directory(target))
        {
            std::cerr << "Expected target path to point to a directory." << std::endl;
            return 1;
        }

        if (!std::filesystem::is_empty(target))
        {
            std::cerr << "Expected target path to point to an empty directory." << std::endl;
            return 1;
        }

        std::ofstream melToml(target / "mel.toml");
        if (!melToml.is_open())
        {
            std::cerr << "Failed to open mel.toml file." << std::endl;
            return 1;
        }

        melToml << "project = \"Project Name\""  << "\n";
        melToml << "authors = [\"Author 1 Name\", \"Author 2 Name\"]" << "\n";
        melToml << "entry_point = \"src/init.luau\"" << "\n";
        melToml << "target_compile_scripts = [\"src/*.luau\"]" << "\n";
        melToml << "target_exclude_files = []" << "\n";

        melToml.close();

        std::error_code ec;
        std::filesystem::create_directory(target / "src", ec);
        if (ec)
        {
            std::cerr << "Caught error code from directory creation: " << ec << std::endl;
            return 1;
        }

        std::ofstream initLuau(target / "src" / "init.luau");
        if (!initLuau.is_open())
        {
            std::cerr << "Failed to open init.luau file." << std::endl;
            return 1;
        }

        initLuau << "-- Write your code here!" << "\n";
        initLuau << "print(\"Hello, World!\")" << "\n";

        initLuau.close();
    }

    if (std::string(argv[1]) == "run")
    {

    }

    if (std::string(argv[1]) == "export")
    {

    }

    return 0;
}
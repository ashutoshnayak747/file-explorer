// src/main.cpp
#include <iostream>
#include <sstream>
#include <vector>
#include <string>
#include "explorer.h"

static std::vector<std::string> split_args(const std::string &s) {
    std::istringstream iss(s);
    std::vector<std::string> out;
    std::string tok;
    while (iss >> tok) out.push_back(tok);
    return out;
}

int main() {
    FileExplorer fe;

    std::cout << "\n==============================\n";
    std::cout << "📁  FILE EXPLORER \n";
    std::cout << "==============================\n";
    fe.show_help();
    std::cout << "--------------------------------------\n";
    std::cout << "Type a command below to perform an operation.\n";
    std::cout << "Type 'exit' or 'quit' to stop.\n\n";

    std::string line;
    while (true) {
        std::cout << "fe> ";
        if (!std::getline(std::cin, line)) break;

        std::istringstream iss(line);
        std::string cmd;
        iss >> cmd;
        std::string rest;
        std::getline(iss, rest);
        if (!rest.empty() && rest.front() == ' ') rest.erase(0, rest.find_first_not_of(' '));
        auto args = split_args(rest);

        bool success = false;  // Track if operation succeeded

        if (cmd == "exit" || cmd == "quit") break;
        else if (cmd == "help") { fe.show_help(); success = true; }
        else if (cmd == "pwd") { std::cout << fe.pwd() << "\n"; success = true; }
        else if (cmd == "ls") {
            fe.ls(args.empty() ? "" : args[0]);
            success = true;
        }
        else if (cmd == "cd") {
            if (args.empty()) std::cout << "cd: missing path\n";
            else { fe.cd(args[0]); success = true; }
        }
        else if (cmd == "mkdir") {
            if (args.empty()) std::cout << "mkdir: missing path\n";
            else { fe.mkdir(args[0]); success = true; }
        }
        else if (cmd == "touch") {
            if (args.empty()) std::cout << "touch: missing file\n";
            else { fe.touch(args[0]); success = true; }
        }
        else if (cmd == "rm") {
            if (args.empty()) std::cout << "rm: missing args\n";
            else if (args[0] == "-r") {
                if (args.size() < 2) std::cout << "Usage: rm -r <dir>\n";
                else { fe.rm_recursive(args[1]); success = true; }
            } else { fe.rm(args[0]); success = true; }
        }
        else if (cmd == "cp") {
            if (args.empty()) std::cout << "cp: missing args\n";
            else if (args[0] == "-r") {
                if (args.size() < 3) std::cout << "Usage: cp -r <src> <dst>\n";
                else { fe.cp_recursive(args[1], args[2]); success = true; }
            } else {
                if (args.size() < 2) std::cout << "Usage: cp <src> <dst>\n";
                else { fe.cp(args[0], args[1]); success = true; }
            }
        }
        else if (cmd == "mv") {
            if (args.size() < 2) std::cout << "Usage: mv <src> <dst>\n";
            else { fe.mv(args[0], args[1]); success = true; }
        }
        else if (cmd == "search") {
            if (args.empty()) std::cout << "search: missing query\n";
            else { fe.search(args[0]); success = true; }
        }
        else if (cmd == "chmod") {
            if (args.size() < 2) std::cout << "Usage: chmod <mode> <path>\n";
            else { fe.chmod(args[0], args[1]); success = true; }
        }
        else if (cmd.empty()) continue;
        else std::cout << "Unknown command: " << cmd << " (type help)\n";

        if (success)
            std::cout << "✅ Operation completed successfully\n";
    }

    std::cout << "\nProgram terminated. Goodbye! 👋\n";
    return 0;
}

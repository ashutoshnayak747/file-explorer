// src/explorer.cpp
#include "explorer.h"
#include <filesystem>
#include <iostream>
#include <iomanip>
#include <fstream>
#include <algorithm>
#include <sys/stat.h>
#include <unistd.h>

namespace fs = std::filesystem;

FileExplorer::FileExplorer() {}

std::string FileExplorer::pwd() {
    return fs::current_path().string();
}

void FileExplorer::show_help() {
    std::cout <<
    "Commands:\n"
    "  ls [path]               - list directory\n"
    "  cd <dir>                - change directory\n"
    "  pwd                     - show current directory\n"
    "  mkdir <dir>             - create directory\n"
    "  touch <file>            - create empty file\n"
    "  rm <file>               - remove file\n"
    "  rm -r <dir>             - remove directory recursively\n"
    "  cp <src> <dst>          - copy file\n"
    "  cp -r <src> <dst>       - copy directory recursively\n"
    "  mv <src> <dst>          - move/rename\n"
    "  search <name>           - search recursively for name substring\n"
    "  chmod <mode> <path>     - change permission (octal like 755)\n"
    "  help                    - show this\n"
    "  exit                    - quit\n";
}

static std::string perms_to_string(fs::perms p) {
    std::string s = "";
    s += ( (p & fs::perms::owner_read) != fs::perms::none ) ? 'r' : '-';
    s += ( (p & fs::perms::owner_write) != fs::perms::none ) ? 'w' : '-';
    s += ( (p & fs::perms::owner_exec) != fs::perms::none ) ? 'x' : '-';
    s += ( (p & fs::perms::group_read) != fs::perms::none ) ? 'r' : '-';
    s += ( (p & fs::perms::group_write) != fs::perms::none ) ? 'w' : '-';
    s += ( (p & fs::perms::group_exec) != fs::perms::none ) ? 'x' : '-';
    s += ( (p & fs::perms::others_read) != fs::perms::none ) ? 'r' : '-';
    s += ( (p & fs::perms::others_write) != fs::perms::none ) ? 'w' : '-';
    s += ( (p & fs::perms::others_exec) != fs::perms::none ) ? 'x' : '-';
    return s;
}

void FileExplorer::ls(const std::string &path) {
    fs::path p = path.empty() ? fs::current_path() : fs::path(path);
    try {
        if (!fs::exists(p)) { std::cout << "Path not found: " << p << "\n"; return; }
        for (auto &entry : fs::directory_iterator(p)) {
            auto info = entry.path();
            std::uintmax_t sz = 0;
            try { if (fs::is_regular_file(info)) sz = fs::file_size(info); } catch(...) {}
            auto perms = perms_to_string(fs::status(info).permissions());
            std::cout << perms << " " << std::setw(10) << sz << " " << info.filename().string() << "\n";
        }
    } catch (const fs::filesystem_error &e) {
        std::cout << "ls error: " << e.what() << "\n";
    }
}

void FileExplorer::cd(const std::string &path) {
    try {
        if (path.empty()) { std::cout << "cd: missing path\n"; return; }
        fs::path p(path);
        fs::current_path(p);
    } catch (const fs::filesystem_error &e) {
        std::cout << "cd error: " << e.what() << "\n";
    }
}

void FileExplorer::mkdir(const std::string &path) {
    try {
        if (path.empty()) { std::cout << "mkdir: missing path\n"; return; }
        fs::create_directories(path);
    } catch (const fs::filesystem_error &e) {
        std::cout << "mkdir error: " << e.what() << "\n";
    }
}

void FileExplorer::touch(const std::string &path) {
    try {
        if (path.empty()) { std::cout << "touch: missing file\n"; return; }
        std::ofstream ofs(path, std::ios::app);
    } catch (...) { std::cout << "touch error\n"; }
}

void FileExplorer::rm(const std::string &path) {
    if (path.empty()) { std::cout << "rm: missing path\n"; return; }
    try {
        fs::path p(path);
        if (!fs::exists(p)) { std::cout << "rm: not found\n"; return; }
        if (fs::is_directory(p)) {
            std::cout << "Use rm -r <dir> for directories\n";
            return;
        }
        fs::remove(p);
    } catch (const fs::filesystem_error &e) {
        std::cout << "rm error: " << e.what() << "\n";
    }
}

void FileExplorer::rm_recursive(const std::string &path) {
    if (path.empty()) { std::cout << "rm: missing path\n"; return; }
    try {
        fs::path p(path);
        if (!fs::exists(p)) { std::cout << "rm: not found\n"; return; }
        fs::remove_all(p);
    } catch (const fs::filesystem_error &e) {
        std::cout << "rm error: " << e.what() << "\n";
    }
}

void FileExplorer::cp(const std::string &src, const std::string &dst) {
    if (src.empty() || dst.empty()) { std::cout << "cp: src and dst required\n"; return; }
    try {
        fs::path s(src), d(dst);
        if (!fs::exists(s)) { std::cout << "cp: source not found\n"; return; }
        if (fs::is_directory(s)) {
            std::cout << "cp: source is a directory; use cp -r to copy directories\n";
            return;
        } else {
            // If destination is directory, copy into it
            if (fs::exists(d) && fs::is_directory(d)) d /= s.filename();
            fs::copy_file(s, d, fs::copy_options::overwrite_existing);
        }
    } catch (const fs::filesystem_error &e) {
        std::cout << "cp error: " << e.what() << "\n";
    }
}

void FileExplorer::cp_recursive(const std::string &src, const std::string &dst) {
    if (src.empty() || dst.empty()) { std::cout << "cp: src and dst required\n"; return; }
    try {
        fs::path s(src), d(dst);
        if (!fs::exists(s)) { std::cout << "cp: source not found\n"; return; }
        // If copying directory into existing dir, create inside it.
        if (fs::is_directory(s)) {
            fs::path target = d;
            if (fs::exists(d) && fs::is_directory(d)) target /= s.filename();
            // recursive copy using copy_options::recursive if available
            fs::create_directories(target);
            for (auto &entry : fs::recursive_directory_iterator(s)) {
                auto rel = fs::relative(entry.path(), s);
                auto destpath = target / rel;
                if (fs::is_directory(entry.path())) fs::create_directories(destpath);
                else fs::copy_file(entry.path(), destpath, fs::copy_options::overwrite_existing);
            }
        } else {
            // src is file => simple copy
            fs::path target = d;
            if (fs::exists(d) && fs::is_directory(d)) target /= s.filename();
            fs::copy_file(s, target, fs::copy_options::overwrite_existing);
        }
    } catch (const fs::filesystem_error &e) {
        std::cout << "cp error: " << e.what() << "\n";
    }
}

void FileExplorer::mv(const std::string &src, const std::string &dst) {
    if (src.empty() || dst.empty()) { std::cout << "mv: src and dst required\n"; return; }
    try {
        if (!fs::exists(src)) { std::cout << "mv: source not found\n"; return; }
        fs::rename(src, dst);
    } catch (const fs::filesystem_error &e) {
        std::cout << "mv error: " << e.what() << "\n";
    }
}

void FileExplorer::search(const std::string &query) {
    if (query.empty()) { std::cout << "search: query required\n"; return; }
    try {
        for (auto &p : fs::recursive_directory_iterator(fs::current_path())) {
            std::string name = p.path().filename().string();
            std::string lower_name = name; std::string lower_q = query;
            std::transform(lower_name.begin(), lower_name.end(), lower_name.begin(), ::tolower);
            std::transform(lower_q.begin(), lower_q.end(), lower_q.begin(), ::tolower);
            if (lower_name.find(lower_q) != std::string::npos) {
                std::cout << p.path().string() << "\n";
            }
        }
    } catch (const fs::filesystem_error &e) {
        std::cout << "search error: " << e.what() << "\n";
    }
}

void FileExplorer::chmod(const std::string &mode, const std::string &path) {
    if (mode.empty() || path.empty()) { std::cout << "chmod: mode and path required\n"; return; }
    try {
        int m = std::stoi(mode, nullptr, 8); // parse octal
        if (::chmod(path.c_str(), m) != 0) {
            perror("chmod failed");
        }
    } catch (...) {
        std::cout << "chmod: invalid mode or path\n";
    }
}

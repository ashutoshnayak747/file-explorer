// src/explorer.h
#pragma once
#include <string>

class FileExplorer {
public:
    FileExplorer();
    std::string pwd();
    void show_help();
    void ls(const std::string &path = "");
    void cd(const std::string &path);
    void mkdir(const std::string &path);
    void touch(const std::string &path);
    void rm(const std::string &path);                    // remove a file
    void rm_recursive(const std::string &path);          // remove directory recursively
    void cp(const std::string &src, const std::string &dst);         // copy file
    void cp_recursive(const std::string &src, const std::string &dst); // copy directory recursively
    void mv(const std::string &src, const std::string &dst);
    void search(const std::string &query);
    void chmod(const std::string &mode, const std::string &path);
};


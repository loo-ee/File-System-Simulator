#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <emscripten/emscripten.h>
#include "Tree.h"

static FileSystem<std::string>* g_fs = nullptr;
static std::string g_cwd = "/";

static std::string resolveDirPath(const std::string& input) {
    if (input.empty() || input == ".") return g_cwd;
    if (input == "/") return "/";

    std::string raw = (input.front() == '/') ? input : (g_cwd + input);
    std::vector<std::string> parts;
    std::stringstream ss(raw);
    std::string seg;
    while (std::getline(ss, seg, '/')) {
        if (seg.empty() || seg == ".") continue;
        if (seg == "..") {
            if (!parts.empty()) parts.pop_back();
        } else {
            parts.push_back(seg);
        }
    }
    std::string out = "/";
    for (const auto& p : parts) out += p + "/";
    return out;
}

static std::string resolveAnyPath(const std::string& input) {
    if (input.empty()) return g_cwd;
    if (input.front() == '/') return input;
    return g_cwd + input;
}

static void ensure_fs() {
    if (!g_fs) {
        g_fs = new FileSystem<std::string>();
        g_cwd = "/";
        g_fs->add("", "dir", "portfolio/", "/");
        g_fs->add("Jann Louie Almirante — Systems Engineer & Full Stack Developer", "file", "about.md", "/portfolio/");
        g_fs->add("Multi-tenant BM25 + FAISS RAG pipeline (+35-45% relevance, ~45ms p95)", "file", "rag-case-study.md", "/portfolio/");
        g_fs->add("Multi-AZ AWS VPC/ECS/RDS (~99% uptime, -30-40% DB redundancy)", "file", "aws-architecture.md", "/portfolio/");
    }
}

extern "C" {

EMSCRIPTEN_KEEPALIVE
void fs_exec(const char* raw) {
    ensure_fs();
    std::string line(raw ? raw : "");
    std::istringstream iss(line);
    std::string cmd;
    iss >> cmd;

    if (cmd.empty()) return;

    if (cmd == "help") {
        std::cout << "C++ FileSystem<string> WASM Commands (cwd: " << g_cwd << "):" << std::endl;
        std::cout << "  cd <dir | .. | />         Traverse directories (e.g. cd portfolio, cd ..)" << std::endl;
        std::cout << "  pwd                       Print current directory path" << std::endl;
        std::cout << "  tree                      Show System Tree highlighting current directory" << std::endl;
        std::cout << "  ls                        Show System Tree CMD-mode" << std::endl;
        std::cout << "  cat <file | path>         Print file contents" << std::endl;
        std::cout << "  mkdir <name>              Create folder inside current directory" << std::endl;
        std::cout << "  touch <name> [content]    Create file inside current directory" << std::endl;
        std::cout << "  rm <name | path>          Delete file or folder" << std::endl;
        std::cout << "  mv <name | path> <new>    Rename file or folder" << std::endl;
        std::cout << "  reset                     Reinitialize FileSystem<string>" << std::endl;
        std::cout << "  exit                      Return to main portfolio shell" << std::endl;
        return;
    }

    if (cmd == "pwd") {
        std::cout << g_cwd << std::endl;
        return;
    }

    if (cmd == "cd") {
        std::string target;
        iss >> target;
        if (target.empty()) {
            g_cwd = "/";
            std::cout << "[cwd] " << g_cwd << std::endl;
            return;
        }
        std::string next = resolveDirPath(target);
        if (!g_fs->verifyPath(next)) {
            std::cout << "[INFO] Directory not found: " << next << std::endl;
            return;
        }
        g_cwd = next;
        std::cout << "[cwd] " << g_cwd << std::endl;
        return;
    }

    if (cmd == "tree") {
        g_fs->print(1, g_cwd);
        std::cout << std::endl;
        return;
    }

    if (cmd == "ls") {
        g_fs->print(0, g_cwd);
        std::cout << std::endl;
        return;
    }

    if (cmd == "cat") {
        std::string target;
        iss >> target;
        if (target.empty()) {
            std::cout << "Usage: cat <fileName | /full/path>" << std::endl;
            return;
        }
        std::string full = resolveAnyPath(target);
        std::string content;
        if (!g_fs->readFile(full, content)) {
            std::cout << "[INFO] File not found (or is a directory): " << full << std::endl;
            return;
        }
        std::cout << content << std::endl;
        return;
    }

    if (cmd == "mkdir") {
        std::string name;
        iss >> name;
        if (name.empty()) {
            std::cout << "Usage: mkdir <folderName>" << std::endl;
            return;
        }
        if (name.back() != '/') name += '/';
        if (g_fs->verifyPath(g_cwd + name)) {
            std::cout << "[INFO] Folder already exists: " << g_cwd + name << std::endl;
            return;
        }
        g_fs->add("", "dir", name, g_cwd);
        return;
    }

    if (cmd == "touch") {
        std::string name, content;
        iss >> name;
        std::getline(iss >> std::ws, content);
        if (name.empty()) {
            std::cout << "Usage: touch <fileName> [content]" << std::endl;
            return;
        }
        if (g_fs->verifyPath(g_cwd + name)) {
            std::cout << "[INFO] File already exists: " << g_cwd + name << std::endl;
            return;
        }
        g_fs->add(content.empty() ? "(empty)" : content, "file", name, g_cwd);
        return;
    }

    if (cmd == "rm") {
        std::string target;
        iss >> target;
        if (target.empty()) {
            std::cout << "Usage: rm <name | /full/path>" << std::endl;
            return;
        }
        std::string full = resolveAnyPath(target);
        if (!g_fs->verifyPath(full) && full.back() != '/' && g_fs->verifyPath(full + "/")) {
            full += "/";
        }
        if (!g_fs->verifyPath(full)) {
            std::cout << "[INFO] Path not found: " << full << std::endl;
            return;
        }
        g_fs->deleteFile(full);
        std::cout << "[OK] Deleted: " << full << std::endl;
        return;
    }

    if (cmd == "mv") {
        std::string target, newName;
        iss >> target >> newName;
        if (target.empty() || newName.empty()) {
            std::cout << "Usage: mv <name | /full/path> <newName>" << std::endl;
            return;
        }
        std::string full = resolveAnyPath(target);
        if (!g_fs->verifyPath(full) && full.back() != '/' && g_fs->verifyPath(full + "/")) {
            full += "/";
        }
        g_fs->renameFile(full, newName);
        std::cout << "[OK] Renamed " << full << " -> " << newName << std::endl;
        return;
    }

    if (cmd == "reset") {
        delete g_fs;
        g_fs = nullptr;
        ensure_fs();
        std::cout << "[OK] Reinitialized C++ FileSystem<string> (cwd: /)." << std::endl;
        return;
    }

    std::cout << "[fs-sim] Unknown command: " << cmd << " (type 'help')" << std::endl;
}

}

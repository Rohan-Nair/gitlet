#include "utils/helpers.h"
#include <filesystem>
#include <fstream>
#include <functional>
#include <iostream>
#include <string>
#include <unordered_set>
#include <vector>
using namespace std;

// globals
namespace fs = filesystem;
const string folder_name = ".gitlet";

// function <return_type(arg1, arg2)> name
using func = function<int(vector<string>)>;

class Git {
public:
  void show_all_help() {
    ifstream helpfile("helps/all_help.txt");
    if (!helpfile.is_open()) {
      cerr << "Help is not available now!" << endl;
    }
    string line;
    while (getline(helpfile, line)) {
      cout << line << endl;
    };

    helpfile.close();
  }

  int show_status() {
    if (!fs::exists(folder_name)) {
      cerr << "\033[31m"
           << "Fatal: This is not a gitlet repository"
           << "\033[0m" << std::endl;
      return 1;
    }
    if (!fs::exists(folder_name + "staging")) {
      unordered_set<string> default_ignore_files = {"./.git", "./.gitlet"};
      cout << "Untracked files:" << endl;
      for (auto itr : fs::directory_iterator("./")) {
        string itr_path = itr.path();
        itr_path = trim(itr_path, "\"");
        if (default_ignore_files.find(itr_path) == default_ignore_files.end())
          cout << "\033[31m" << "\t" << itr_path << "\033[0m" << std::endl;
      }
      return 0;
    } else {
      cout << "TO BE IMPLEMENTED" << endl;
      return 0;
    }
  }

  int init_git_repo() {
    if (fs::exists(folder_name) && fs::is_directory(folder_name)) {
      cerr << "\033[33m"
           << "Seems like this is already a gitlet directory"
           << "\033[0m" << std::endl;
      return 1;
    } else {
      fs::create_directory(folder_name);
      fs::create_directories(folder_name + "/refs");
      fs::create_directories(folder_name + "/refs/heads");
      fs::create_directories(folder_name + "/objects");

      ofstream head(folder_name + "/HEAD");
      if (head.is_open()) {
        head << "ref: refs/heads/master\n";
        head.close();
      }

      cout << "Initialized empty gitlet repository : "
           << fs::current_path().filename() << endl;
      return 0;
    }
  }

  int add_files(vector<string> args) {
    if (args.size() == 0) {
      // show error and how to use the commands
    }
    cout << "added files" << endl;
    return 0;
  }
};

int main(int argc, char *argv[]) {
  vector<string> commands = {"help", "init", "add", "status"};

  unordered_map<string, func> keys = {{commands[0],
                                       [](vector<string>) -> int {
                                         Git git;
                                         git.show_all_help();
                                         return 0;
                                       }},
                                      {commands[1],
                                       [](vector<string>) -> int {
                                         Git git;
                                         git.init_git_repo();
                                         return 0;
                                       }},
                                      {commands[2],
                                       [](vector<string> args) -> int {
                                         Git git;
                                         git.add_files(args);
                                         return 0;
                                       }},
                                      {commands[3], [](vector<string>) -> int {
                                         Git git;
                                         git.show_status();
                                         return 0;
                                       }}};

  if (argc < 2) {
    cerr << "No commands provided" << endl;
    Git().show_all_help();
    return 1;
  }

  string command = argv[1];

  if (keys.find(command) == keys.end()) {
    Git().show_all_help();
    return 0;
  } else {
    vector<string> args;
    for (int i = 2; i < argc; i++) {
      args.push_back(argv[i]);
    }
    int exit_code = keys[command](args);
    return exit_code;
  }

  return 0;
}

#include <iostream>
#include <fstream>
#include <string>
#include "FileManager.h"
#include "Book.h"
#include "Member.h"
using namespace std;

FileManager::FileManager(string bFile, string mfile ):bookFile(bFile), memberFile{}

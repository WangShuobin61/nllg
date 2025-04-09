#include <iostream>
#include <fstream>
#include <string>

using namespace std;

int main(int argc, char *argv[]) {
    if (argc != 3) {
        cout << "用法: " << argv[0] << " <源文件> <目标文件>" << endl;
        return 1;
    }

    ifstream source(argv[1]);
    if (!source) {
        cout << "错误：无法打开 " << argv[1] << endl;
        return 1;
    }

    ofstream destination(argv[2]);
    if (!destination) {
        cout << "错误：无法创建或打开 " << argv[2] << endl;
        return 1;
    }

    string line;
    while (getline(source, line)) {
        destination << line << '\n';
    }
    
    source.close();
    destination.close();

    cout << "复制 " << argv[1] << " 复制到 " << argv[2] << " 成功" << endl;

    return 0;
}

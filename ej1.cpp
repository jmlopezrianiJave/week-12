#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cstring>
#include <dirent.h>
#include <omp.h>
using namespace std;

struct RGB { int r, g, b; };

static bool skipToken(istream& in, string& tok) {
    tok.clear();
    while (true) {
        if (!(in >> tok)) return false;
        if (!tok.empty() && tok[0]=='#') { string dummy; getline(in, dummy); continue; }
        return true;
    }
}

static bool readPicture(const string& path, int& W, int& H, int& maxval, vector<RGB>& img) {
    ifstream f(path);
    string t;
    if (!skipToken(f,t) || t!="P3") return false;
    if (!skipToken(f,t)) return false; W = stoi(t);
    if (!skipToken(f,t)) return false; H = stoi(t);
    if (!skipToken(f,t)) return false; maxval = stoi(t);
    img.resize((size_t)W*H);
    for (size_t i=0; i<img.size(); ++i) {
        string r,g,b;
        if (!skipToken(f,r) || !skipToken(f,g) || !skipToken(f,b)) return false;
        img[i] = { stoi(r), stoi(g), stoi(b) };
    }
    return true;
}

static bool writePicture(const string& path, int W, int H, int maxval, const vector<int>& gray) {
    ofstream o(path);
    o << "P2\n" << W << ' ' << H << "\n" << maxval << "\n";
    for (int i=0; i<H; ++i) {
        for (int j=0; j<W; ++j) {
            o << gray[(size_t)i*W + j] << (j+1==W ? '\n' : ' ');
        }
    }
    return (bool)o;
}

int main() {
    const string inDir  = "picturesin";
    const string outDir = "picturesout";

    DIR* d = opendir(inDir.c_str());
    vector<string> inFiles, outFiles;
    while (dirent* e = readdir(d)) {
        const char* name = e->d_name;
        if (strcmp(name, ".")==0 || strcmp(name, "..")==0) continue;
        string inPath = inDir + "/" + string(name);
        inFiles.push_back(inPath);
        string base(name);
        string outPath = outDir + "/" + base.substr(0, base.size() - 4) + ".pgm";
        outFiles.push_back(outPath);
    }
    closedir(d);

    #pragma omp parallel for schedule(dynamic)
    for (int i = 0; i < (int)inFiles.size(); ++i) {
        int W=0, H=0, maxval=255;
        vector<RGB> img;
        if (!readPicture(inFiles[(size_t)i], W, H, maxval, img)) continue;

        vector<int> gray((size_t)W*H);
        for (size_t k=0; k<img.size(); ++k) {
            const RGB& p = img[k];
            int y = (299*p.r + 587*p.g + 114*p.b) / 1000;
            if (y < 0) y = 0; if (y > maxval) y = maxval;
            gray[k] = y;
        }
        writePicture(outFiles[(size_t)i], W, H, maxval, gray);
    }
    return 0;
}

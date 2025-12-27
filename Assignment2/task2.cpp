#include "ds.h"
#include <iostream>
#include <fstream>
#include <cstring>

// g++ -std=c++11 -o task2 task2.cpp


int convert(char a) {return a == '0' ? -1 : 1;}

int min(int a, int b) {return a > b ? b : a;}
int max(int a, int b) {return a > b ? a : b;}
    
int getPos1or2(const int* binseq, int pos1or2, int count, int size) {
    if (count == 0) return pos1or2;
    if (pos1or2 >= size) return -1;

    if (count > 0) pos1or2--;
    else pos1or2++;
    count += binseq[pos1or2];

    return getPos1or2(binseq, pos1or2, count, size);
}

void getAncestor(const int* binseq, int &pos1, int &pos2, int size) {
    if (pos1 > pos2) return;
    if (pos2 >= size - 1) return;
    if (pos1 <= 0) return;
    pos1 = getPos1or2(binseq, pos1, 1, size);
    pos2 = getPos1or2(binseq, pos2, -1, size);
}

void GeneralTree::buildFromSequence(const char* binseq, int len) {
    /////////////////////////////////////////////////////////
    //////////  TODO: Implement From Here      //////////////
    this->N = len;
    this->_binSeq = new int[this->N];

    for (int i = 0; i < this->N; i++)
        this->_binSeq[i] = convert(binseq[i]);
    ///////////      End of Implementation      /////////////
    /////////////////////////////////////////////////////////
}

int opposite(int a) {return a == 1? -1: 1;}

void GeneralTree::findRemoval(int X, int Y, int &outEnter, int &outExit) const {
    /////////////////////////////////////////////////////////
    //////////  TODO: Implement From Here      //////////////
    
    X--; Y--;
    int secondPosX = getPos1or2(this->_binSeq, X, this->_binSeq[X], this->N);
    int secondPosY = getPos1or2(this->_binSeq, Y, this->_binSeq[Y], this->N);

    int pos1X = min(X, secondPosX);
    int pos2X = max(X, secondPosX);
    int pos1Y = min(Y, secondPosY);
    int pos2Y = max(Y, secondPosY);
    

    bool XinCenter = pos1Y <= pos1X && pos2Y >= pos2X;
    bool YinCenter = pos1X <= pos1Y && pos2X >= pos2Y;

    while (!XinCenter && !YinCenter) {
        getAncestor(this->_binSeq, pos1X, pos2X, this->N);
        XinCenter = pos1Y <= pos1X && pos2Y >= pos2X;
        YinCenter = pos1X <= pos1Y && pos2X >= pos2Y;
    }

    if (YinCenter) {
        outEnter = pos1X + 1;
        outExit = pos2X + 1;
    } else if (XinCenter) {
        outEnter = pos1Y + 1;
        outExit = pos2Y + 1;
    }

    ///////////      End of Implementation      /////////////
    /////////////////////////////////////////////////////////
}

/////////////////////////////////////////////////////////
//////////  You can implement any other functions ////////

///////////      End of Implementation      /////////////
/////////////////////////////////////////////////////////

/* This is given function. DO NOT MODIFY THIS FUNCTION */
int main(int argc, char* argv[]) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    if (argc < 2) {
        cerr << "Usage: ./task2 <input_file>\n";
        return 1;
    }

    ifstream fin(argv[1]);
    if (!fin) {
        cerr << "Failed to open input file.\n";
        return 1;
    }

    ofstream fout("output2.txt");
    if (!fout) {
        cerr << "Failed to create output2.txt\n";
        return 1;
    }

    int N;
    char seq[2 * MAX_SIZE + 5];
    int X, Y;

    // Read inputs
    if (!(fin >> N)) return 0;
    if (!(fin >> seq)) return 0;
    if (!(fin >> X >> Y)) return 0;

    // Build tree from sequence
    GeneralTree gt;
    gt.setN(N);
    gt.buildFromSequence(seq, 2 * N);

    // Compute node to remove
    int iPos = 0, jPos = 0;
    gt.findRemoval(X, Y, iPos, jPos);

    fout << iPos << ' ' << jPos;

    return 0;
}

#include "markov.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

int main() {
    srand(time(0));
    
    string filename;
    int order;
    int numWordsToGenerate;
    
    cout << "Enter input filename: ";
    cin >> filename;
    
    cout << "Enter order (1, 2, or 3): ";
    cin >> order;
    
    cout << "Enter number of words to generate: ";
    cin >> numWordsToGenerate;
    
    if (order < 1 || order > 3) {
        cout << "Error: Order must be 1, 2, or 3" << endl;
        return 1;
    }
    
    const int MAX_SIZE = 50000;
    string* words = new string[MAX_SIZE];
    string* prefixes = new string[MAX_SIZE];
    string* suffixes = new string[MAX_SIZE];
    
    cout << "Reading file..." << endl;
    int wordCount = readWordsFromFile(filename, words, MAX_SIZE);
    
    if (wordCount == -1) {
        cout << "Error: Could not open file " << filename << endl;
        delete[] words;
        delete[] prefixes;
        delete[] suffixes;
        return 1;
    }
    
    cout << "\nRead " << wordCount << " words from file." << endl;
    
    cout << "Building chain..." << endl;
    int chainSize = buildMarkovChain(words, wordCount, order, prefixes, suffixes, MAX_SIZE);
    
    if (chainSize == 0) {
        cout << "Error: Could not build chain (file too small?)" << endl;
        delete[] words;
        delete[] prefixes;
        delete[] suffixes;
        return 1;
    }
    
    cout << "Built chain with " << chainSize << " entries." << endl;
    
    cout << "Generating text..." << endl;
    cout << "\nGenerated text:\n";
    string output = generateText(prefixes, suffixes, chainSize, order, numWordsToGenerate);
    cout << output << endl;
    
    delete[] words;
    delete[] prefixes;
    delete[] suffixes;
    
    return 0;
}

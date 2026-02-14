#include "markov.h"
#include <fstream>
#include <cstdlib>
using namespace std;

string joinWords(const string words[], int startIndex, int count) {
    string result = "";
    
    for (int i = 0; i < count; i++) {
        result += words[startIndex + i];
        if (i < count - 1) {
            result += " ";
        }
    }
    
    return result;
}

int readWordsFromFile(string filename, string words[], int maxWords) {
    ifstream inputFile;
    inputFile.open(filename);
    
    if (!inputFile.is_open()) {
        return -1;
    }
    
    int counter = 0;
    while (counter < maxWords && inputFile >> words[counter]) {
        counter++;
    }
    
    inputFile.close();
    return counter;
}

int buildMarkovChain(const string words[], int numWords, int order,
                     string prefixes[], string suffixes[],
                     int maxChainSize) {
    int count = 0;
    
    for (int i = 0; i <= numWords - order - 1; i++) {
        if (count >= maxChainSize) {
            break;
        }
        
        string prefix = joinWords(words, i, order);
        string suffix = words[i + order];
        
        prefixes[count] = prefix;
        suffixes[count] = suffix;
        count++;
    }
    
    return count;
}

string getRandomSuffix(const string prefixes[], const string suffixes[],
                            int chainSize, string currentPrefix) {
    int matchCount = 0;
    for (int i = 0; i < chainSize; i++) {
        if (prefixes[i] == currentPrefix) {
            matchCount++;
        }
    }
    
    if (matchCount == 0) {
        return "";
    }
    
    int pick = rand() % matchCount;
    
    int currentMatch = 0;
    for (int i = 0; i < chainSize; i++) {
        if (prefixes[i] == currentPrefix) {
            if (currentMatch == pick) {
                return suffixes[i];
            }
            currentMatch++;
        }
    }
    
    return "";
}

string getRandomPrefix(const string prefixes[], int chainSize) {
    int index = rand() % chainSize;
    return prefixes[index];
}

string generateText(const string prefixes[], const string suffixes[],
                         int chainSize, int order, int numWords) {
    string currentPrefix = getRandomPrefix(prefixes, chainSize);
    string result = currentPrefix;
    
    string lastWords[10];
    
    if (order == 1) {
        lastWords[0] = currentPrefix;
    } else {
        int wordStart = 0;
        int wordIndex = 0;
        for (size_t i = 0; i <= currentPrefix.length(); i++) {
            if (i == currentPrefix.length() || currentPrefix[i] == ' ') {
                if (i > wordStart) {
                    lastWords[wordIndex] = currentPrefix.substr(wordStart, i - wordStart);
                    wordIndex++;
                }
                wordStart = i + 1;
            }
        }
    }
    
    for (int i = 0; i < numWords; i++) {
        string newWord = getRandomSuffix(prefixes, suffixes, chainSize, currentPrefix);
        
        if (newWord == "") {
            break;
        }
        
        result += " " + newWord;
        
        if (order == 1) {
            currentPrefix = newWord;
            lastWords[0] = newWord;
        } else {
            for (int j = 0; j < order - 1; j++) {
                lastWords[j] = lastWords[j + 1];
            }
            lastWords[order - 1] = newWord;
            currentPrefix = joinWords(lastWords, 0, order);
        }
    }
    
    return result;
}

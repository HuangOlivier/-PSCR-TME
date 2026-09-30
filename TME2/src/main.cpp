#include <iostream>
#include <fstream>
#include <regex>
#include <chrono>
#include <string>
#include <algorithm>
#include <vector>
#include "FreqMap.h"

// helper to clean a token (keep original comments near the logic)
static std::string cleanWord(const std::string& raw) {
	// une regex qui reconnait les caractères anormaux (négation des lettres)
	static const std::regex re( R"([^a-zA-Z])");
	// élimine la ponctuation et les caractères spéciaux
	std::string w = std::regex_replace(raw, re, "");
	// passe en lowercase
	std::transform(w.begin(), w.end(), w.begin(), ::tolower);
	return w;
}

size_t getFrequency(const std::vector<WordCount>& seen, const std::string& word) {
	for (const auto& mot : seen) {
		if (mot.first == word) {
			return mot.second;
		}
	}
	return 0;
}
void sortAndPrintTop(std::vector<WordCount>& dico, size_t topN = 10){
	std::sort(dico.begin(),dico.end(),[] (const auto& a, const auto& b){return a.second>b.second;});
	size_t n = std::min(topN, dico.size());

for (size_t i = 0; i < n; i++) {
    std::cout << dico[i].first << " : " << dico[i].second << std::endl;
}

}

int main(int argc, char** argv) {
	using namespace std;
	using namespace std::chrono;

	// Allow filename as optional first argument, default to project-root/WarAndPeace.txt
	// Optional second argument is mode (e.g. "count" or "unique").
	string filename = "../WarAndPeace.txt";
	string mode = "count";
	if (argc > 1) filename = argv[1];
	if (argc > 2) mode = argv[2];

	ifstream input(filename);
	if (!input.is_open()) {
		cerr << "Could not open '" << filename << "'. Please provide a readable text file as the first argument." << endl;
		cerr << "Usage: " << (argc>0?argv[0]:"countword") << " [path/to/textfile]" << endl;
		return 2;
	}
	cout << "Parsing " << filename << " (mode=" << mode << ")" << endl;

	auto start = steady_clock::now();

	// prochain mot lu
	string word;

	if (mode == "count") {
		size_t nombre_lu = 0;

		// default counting mode: count total words
		while (input >> word) {
			// élimine la ponctuation et les caractères spéciaux
			word = cleanWord(word);
			// un token sans aucune lettre (e.g. "--" ou "1812") devient vide : on l'ignore
			if (word.empty()) continue;

			// word est maintenant "tout propre"
			//if (nombre_lu % 100 == 0)
				// on affiche un mot "propre" sur 100
			//	cout << nombre_lu << ": "<< word << endl;
			nombre_lu++;
		}
	input.close();
	cout << "Finished parsing." << endl;
	cout << "Found a total of " << nombre_lu << " words." << endl;

	} else if (mode == "unique") {
		// skeleton for unique mode
		// before the loop: declare a vector "seen"
		// TODO:DONE
		vector<string> seen;
		while (input >> word) {
			// élimine la ponctuation et les caractères spéciaux
			word = cleanWord(word);
			if (word.empty()) continue;
			bool nouveau=true;
			// add to seen if it is new
			// TODO:DONE
			for (const string& mot:seen ){
				if (mot == word){
					nouveau=false;
					break;

				}
			}
			if (nouveau == true)
				seen.push_back(word);
		}
	input.close();
	// TODO:DONE
	cout << "Found " << seen.size() << " unique words." << endl;

	} else if (mode == "freq") {	
		vector<WordCount> seen;
		while (input >> word) {
			bool nouveau=true;
			word = cleanWord(word);
			if (word.empty()) continue;
			for (auto& mot:seen){ 
				if (mot.first == word){
					mot.second+=1;
					nouveau =false;
					break;
				}
			}
			if(nouveau == true)
				seen.push_back({word,1});
		}
		cout << "Found " << seen.size() << " unique words." << endl;
		cout << "war : " << getFrequency(seen, "war") << endl;
		cout << "peace : " << getFrequency(seen, "peace") << endl;
		cout << "toto : " << getFrequency(seen, "toto") << endl;
		sortAndPrintTop(seen);
	input.close();
	} else if (mode == "freqstd") {	
		unordered_map<string,int> map;
		while (input >> word) {
			word = cleanWord(word);
			if (word.empty()) continue;
			map[word]++;

		}
		vector<WordCount> seen(map.begin(),map.end());
		cout << "Found " << seen.size() << " unique words." << endl;
		cout << "war : " << getFrequency(seen, "war") << endl;
		cout << "peace : " << getFrequency(seen, "peace") << endl;
		cout << "toto : " << getFrequency(seen, "toto") << endl;
		sortAndPrintTop(seen);
	input.close();

	} else {
		// unknown mode: print usage and exit
		cerr << "Unknown mode '" << mode << "'. Supported modes: count, unique" << endl;
		input.close();
		return 1;
	}

	// print a single total runtime for successful runs
	auto end = steady_clock::now();
	cout << "Total runtime (wall clock) : " << duration_cast<milliseconds>(end - start).count() << " ms" << endl;

	return 0;
}

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <map>
#include <set>
#include <algorithm>
#include <cmath>
#include <iomanip>
using namespace std;

vector<string> split(const string &s, char delim) {
	vector<string> elems;
	stringstream ss(s);
	string item;
	while (getline(ss, item, delim)) {
		item.erase(0, item.find_first_not_of(" \t"));
		item.erase(item.find_last_not_of(" \t") + 1);
		if (!item.empty())
			elems.push_back(item);
	}
	return elems;
}

string spaces(const string &str) {
	string res;
	bool spaceFlag = false;
	for (char c : str) {
		if (c == ' ' || c == '\t') {
			if (!spaceFlag) {
				res += ' ';
				spaceFlag = true;
			}
		} else {
			res += c;
			spaceFlag = false;
		}
	}
	return res;
}

int main() {
	setlocale(LC_ALL, "Russian");
	ifstream infile("input.txt");
	ofstream outfile("output.txt");
	
	if (!infile.is_open()) {
		cerr << "Не открылся input.txt" << endl;
		return 1;
	}
	
	string line;
	vector<string> participants;
	map<string, double> totalExpenses;
	map<string, double> totalConsumed;
	
	while (getline(infile, line)) {
		line = spaces(line);
		if (line.empty()) continue;
		break;
	}
	
	vector<string> tokens = split(line, ' ');
	if (tokens.empty()) {
		cerr << "Первая строка пустая" << endl;
		return 1;
	}
	
	int n = 0;
	try {
		n = stoi(tokens[0]);
	} catch (...) {
		cerr << "Неверное количество участников" << endl;
		return 1;
	}
	
	if (int(tokens.size()) != n + 1) {
		cerr << "Несоответствие количества участников" << endl;
	}
	
	for (int i = 1; i < int(tokens.size()) && i <= n; ++i) {
		participants.push_back(tokens[i]);
		totalExpenses[tokens[i]] = 0.0;
		totalConsumed[tokens[i]] = 0.0;
	}
	
	set<string> participantSet(participants.begin(), participants.end());
	
	while (getline(infile, line)) {
		line = spaces(line);
		if (line.empty()) continue;
		
		string payer;
		double amount = 0.0;
		vector<string> excluded;
		
		size_t slashPos = line.find('/');
		string mainPart, excludedPart;
		if (slashPos != string::npos) {
			mainPart = line.substr(0, slashPos);
			excludedPart = line.substr(slashPos + 1);
			mainPart.erase(mainPart.find_last_not_of(" \t") + 1);
			excludedPart.erase(0, excludedPart.find_first_not_of(" \t"));
			excludedPart.erase(excludedPart.find_last_not_of(" \t") + 1);
			
			if (!excludedPart.empty()) {
				excluded = split(excludedPart, ',');
			}
		} else {
			mainPart = line;
		}
		
		vector<string> mainTokens = split(mainPart, ' ');
		if (mainTokens.size() < 2) continue;
		
		payer = mainTokens[0];
		try {
			amount = stod(mainTokens[1]);
		} catch (...) {
			continue;
		}
		
		if (participantSet.find(payer) == participantSet.end()) {
			cerr << "Неизвестный участник: " << payer << endl;
			continue;
		}
		
		totalExpenses[payer] += amount;
		
		set<string> includedSet;
		for (const auto &p : participants) {
			if (find(excluded.begin(), excluded.end(), p) == excluded.end()) {
				includedSet.insert(p);
			}
		}
		
		if (!includedSet.empty()) {
			double share = amount / includedSet.size();
			for (const auto &p : includedSet) {
				totalConsumed[p] += share;
			}
		}
	}
	
	infile.close();
	
	outfile << fixed << setprecision(1);
	for (const auto &name : participants) {
		outfile << name << " " << totalExpenses[name] << " " << totalConsumed[name] << endl;
	}
	
	vector<pair<string, double>> creditors;
	vector<pair<string, double>> debtors;
	
	for (const auto &name : participants) {
		double balance = totalExpenses[name] - totalConsumed[name];
		balance = round(balance * 1e10) / 1e10;
		
		if (balance > 1e-9) {
			creditors.push_back({name, balance});
		} else if (balance < -1e-9) {
			debtors.push_back({name, -balance});
		}
	}
	
	size_t i = 0, j = 0;
	while (i < debtors.size() && j < creditors.size()) {
		double payment = min(debtors[i].second, creditors[j].second);
		
		if (payment > 1e-9) {
			outfile << debtors[i].first << " " << payment << " " << creditors[j].first << endl;
		}
		
		debtors[i].second -= payment;
		creditors[j].second -= payment;
		
		if (debtors[i].second < 1e-9) i++;
		if (creditors[j].second < 1e-9) j++;
	}
	
	outfile.close();
	cout << "Результат записан в output.txt" << endl;
	return 0;
}

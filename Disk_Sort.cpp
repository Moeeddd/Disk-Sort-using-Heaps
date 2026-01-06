#include <iostream>
#include <vector>
#include <fstream>
#include <queue>
#include <random>
#include <string>
#include <functional>
using namespace std;


struct dataPoint {
	int val;
	ifstream* rdr;

	dataPoint(int v, ifstream* r) : val(v), rdr(r) {}

	bool operator>(const dataPoint& d) const {
		return val > d.val;
	}
};


int main()
{
	priority_queue<dataPoint, vector<dataPoint>, greater<dataPoint>> pq;
	priority_queue<int, vector<int>, greater<int>> chunk;
	ofstream write("memory.txt");

	int totalInt = (100 * 1024 * 1024) / 4;   // 100 MB

	for (int i = 0; i < 10 * totalInt; i++) {
		write << rand() % 800 + 1 << " ";
	}
	write.close();

	ifstream fn("memory.txt");
	int count = 0; int value = 0;

	while(fn >> value) 
	{
		count++;
		string filename = "data" + to_string(count) + ".txt";
		ofstream fout(filename);
		chunk.push(value);

		for (int j = 0; j < totalInt && (fn >> value); j++) 
		{
			chunk.push(value);
		}
		while (!chunk.empty())
		{
			auto p = chunk.top(); chunk.pop();
			fout << p << " ";
		}
		fout.close();
	}
	fn.close();

	vector<ifstream*> files;

	for (int i = 1; i <= count; i++) {
		string namefile = "data" + to_string(i) + ".txt";
		ifstream* fin = new ifstream(namefile);
		
		if (fin->is_open()) 
		{
			int firstVal;
			if (*fin >> firstVal) {
				pq.push(dataPoint(firstVal, fin));
				files.push_back(fin);
			}
			else {
				fin->close();
				delete fin;
			}
		}
	}

	ofstream out("FinalOutput.txt");

	while (!pq.empty()) {
		dataPoint curr = pq.top();
		pq.pop();
		out << curr.val << " ";

		int nextVal;
		if (*curr.rdr >> nextVal) {
			pq.push(dataPoint(nextVal, curr.rdr));
		}
		else {
			curr.rdr->close();
		}
	}
	out.close();

	for (ifstream* file : files) {
		delete file;
	}

	return 0;
}
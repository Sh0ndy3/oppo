#include <iostream>
#include <regex>
#include <fstream>
#include <string>
#include <chrono>
#include <algorithm>
#include <iterator>

using namespace std;
using namespace chrono;

string extractData(const string& data, const string& regEx);

class File
{
	string name;
	year_month_day date;
	int size;

public:
	File(string _name, string _date, int _size) 
		: name(_name), size(_size)
	{
		vector<string> ymd;
		stringstream ss(_date);
		string part;
		while (getline(ss, part, '.'))
			ymd.push_back(part);
		date = { year(stoi(ymd[0])),
					 month{static_cast<unsigned>(stoi(ymd[1]))}, 
					 day{static_cast<unsigned>(stoi(ymd[2]))} 
		};
	}

	File(string str) : File(
		extractData(str, R"([A-Za-z]{1,20}\.[a-zA-Z0-9]{1,10})"),
		extractData(str, R"(\d{4}\.\d{2}\.\d{2})"),
		stoi(extractData(str, R"(\d{4,10}(?=\s|$))"))
	) {
	};

	string getFileName() const
	{
		return name;
	}

	string getFileDateString() const
	{
		string out = to_string(int(date.year())) + "." + to_string(unsigned(date.month())) + "." + to_string(unsigned(date.day()));
		return out;
	}

	year_month_day getFileDate() const
	{
		return date;
	}

	int getSize() const
	{
		return size;
	}

	string getDataAboutFile() const
	{
		string outputData;
		string buf;
		buf = getFileName();
		outputData += buf + ' ';
		buf = getFileDateString();
		outputData += buf + ' ';
		buf = to_string(getSize());
		outputData += buf;
		return outputData;
	}
};

void sortingFiles(vector<File>& files);
vector<File> filterFiles(vector<File>& files);

int main()
{
	ifstream in("in.txt");
	string text;
	vector<File> Files, FilesFilter;

	for (int i = 0; !in.eof(); i++)
	{
		getline(in, text);
		if (text == "")
			break;
		try {
			Files.push_back(text);
		}
		catch (string s) {};
	}
	
	sortingFiles(Files);
	Files = filterFiles(Files);
	for(int i = 0;i < Files.size();i++)
		cout << Files[i].getDataAboutFile() << endl;
}

string extractData(const string& data, const string& regEx)
{
	regex name(regEx);

	smatch match;
	regex_search(data, match, name);
	return match.str();
}

void sortingFiles(vector<File>& files)
{
	std::sort(files.begin(), files.end(),
		[](const File& a, const File& b)
		{
			return a.getFileDate() > b.getFileDate();
		});
}

vector<File> filterFiles(vector<File>& files) 
{
	vector<File> result;
	
	copy_if(files.begin(),files.end(),
		back_inserter(result),
		[](const File& file)
		{
			return file.getFileDate().year() >= year{ 2025 };
		}
	);

	return result;
}
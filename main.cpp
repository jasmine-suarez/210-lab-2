// COMSC-110 Term Project
// Programmer: Jasmine Suarez
// Editor(s) used: Notepad++
// Compiler(s) used: GNU Compiler

#include <iostream>
#include <fstream>
#include <cctype>

using namespace std;

struct EmailList
{
	string email;
	EmailList* next;
};

bool isValidEmailCharacter(char c)
{
	if ((c >= 'A' && c <= 'Z') ||
		(c >= 'a' && c <= 'z') ||
		(c >= '0' && c <= '9') ||
		(c == '.') ||
		(c == '-') ||
		(c == '+'))
		return true;
	else
		return false;
}

string toLowerCase(const string& email)
{
	string lowerEmail = email;
	for (int i = 0; i < lowerEmail.length(); i++)
	{
		lowerEmail[i] = tolower(lowerEmail[i]);
	}
	return lowerEmail;
}

int main()
{
	// prompts user for the input filename
	string inputFile;
	string defaultInputFile = "fileContainingEmails.txt";
	cout << "Enter input filename [default: " << defaultInputFile << "]: ";
	getline(cin, inputFile);
	
	if (inputFile == "")
		inputFile = defaultInputFile;
	
	string outputFile;
	string defaultOutputFile;
	
	if (inputFile != defaultInputFile)
		defaultOutputFile = inputFile;
	else
		defaultOutputFile = "copyPasteMyEmails.txt";
	
	// prompts user for the output filename
	cout << "Enter output filename [default: " << defaultOutputFile << "]: ";
	getline(cin, outputFile);
	
	if (outputFile == "")
		outputFile = defaultOutputFile;
	
	cout << "Input file: " << inputFile << endl;
	cout << "Output file: " << outputFile << endl;
	
	// open and read input file
	ifstream fin;
	fin.open(inputFile);
	if (!fin.good()) throw "I/O error";
	
	EmailList* start = 0;
	string line;
	int numEmails = 0;
	
	// check for '@' for each line
	while (getline (fin, line))
	{
		for (int i = 0; i < line.length(); i++)
		{
			if (line[i] == '@')
			{
				// find start of email
				int s = i;
				while (s > 0 && isValidEmailCharacter(line[s - 1]))
					s--;
				
				// find end of email
				int e = i;
				while (e < line.length() - 1 && isValidEmailCharacter(line[e + 1]))
					e++;
				
				EmailList* aEmailList = new EmailList;
				
				aEmailList->email = line.substr(s, e - s + 1);
				
				// find dot
				bool hasDot = false;
				for (int j = i + 1; j <= e; j++)
				{
					if (line[j] == '.')
					{
						hasDot = true;
						break;
					}
				}
				
				// checks for duplicates in list
				if (hasDot)
				{	
					bool isDuplicate = false;
					for (EmailList* p = start; p != 0; p = p->next)
					{
						if (toLowerCase(p->email) == toLowerCase(aEmailList->email))
						{
							isDuplicate = true;
							break;
						}
					}
					
					// add email to list if not duplicate
					if (!isDuplicate)
					{
						aEmailList->next = start;
						start = aEmailList;
						numEmails++;
						
					}
				}
			}
		}
	}
	
	fin.close();
	
	ofstream fout;
	fout.open(outputFile);
	if (!fout.good()) throw "I/O error";
	
	// prints emails onto output file
	for (EmailList* p = start; p != 0; p = p-> next)
	{
		fout << p->email << "; ";
	}
	
	if (numEmails > 0)
	{
		ofstream fout;
		fout.open(outputFile);
		if (!fout.good()) throw "I/O error";
	
		// prints emails onto output file
		for (EmailList* p = start; p != 0; p = p-> next)
		{
			fout << p->email << "; ";
		}
		
		cout << numEmails << " email addresses were found, and copied to the file " <<
		outputFile << "." << endl;
		
		cout << "You can open this file and copy/paste its contents into the " <<
			"\"to\", \"cc\", or \"bcc\" field of any email message." << endl;
		cout << "However, it is recommended to use the \"bcc\" field to avoid sharing " <<
			"all email addresses in the message, to protect their privacy." << endl;
		
		fout.close();
	}
	else
	{
		cout << "Sorry, no email addresses were found in the file " <<
		inputFile << "." << endl;
	}
}
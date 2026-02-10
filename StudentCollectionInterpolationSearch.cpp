

#include <iostream>
#include <string>
#include <vector>
using std::cin; using std::cout;

class studentRecord
{
public:
	studentRecord();
	studentRecord(int newGrade, int newID, std::string newName);
	int grade();
	void setGrade(int newGrade);
	int studentID();
	void setStudentID(int newID);
	std::string name();
	void setStudentName(std::string newName);
	bool isValidGrade(int newGrade) const;
	void displayRecord() const;
	std::string letterGrade() const;
private:
	int _grade;
	int _studentID;
	std::string _name;
};


bool studentRecord::isValidGrade(int newGrade) const
{
	if ((newGrade >= -2) && (newGrade <= 100))
		return true;
	else
		return false;
}
int studentRecord::grade()
{
	return _grade;
}

void studentRecord::setGrade(int newGrade)
{
	_grade = newGrade;
}

int studentRecord::studentID()
{
	return _studentID;
}

void studentRecord::setStudentID(int newID)
{
	_studentID = newID;
}

std::string studentRecord::name()
{
	return _name;
}

void studentRecord::setStudentName(std::string newName)
{
	_name = newName;
}

std::string studentRecord::letterGrade() const
{
	if (!isValidGrade(_grade)) return "ERROR";
	const int NUMBER_CATEGORIES = 11;
	const std::string GRADE_LETTER[NUMBER_CATEGORIES] = { "F", "D", "D+", "C-", "C", "C+", "B-", "B", "B+", "A-", "A" };
	const int LOWEST_GRADE_SCORE[NUMBER_CATEGORIES] = { 0, 60, 67, 70, 73, 77, 80, 83, 87, 90, 93 };
	int category = 0;
	while (category < NUMBER_CATEGORIES && LOWEST_GRADE_SCORE[category] <= _grade)
		category++;
	return GRADE_LETTER[category - 1];
}

studentRecord::studentRecord(int newGrade, int newID, std::string newName)
{
	setGrade(newGrade);
	setStudentID(newID);
	setStudentName(newName);
}

studentRecord::studentRecord()
{
	setGrade(0);
	setStudentID(-1);
	setStudentName("");
}

void studentRecord::displayRecord() const
{
	cout << "\n========================\n";
	cout << _name << "'s Information:\n";
	cout << "ID Number: " << _studentID << '\n';
	cout << "Grade: " << _grade << " | " << letterGrade() << '\n';
	cout << "========================\n";
}

int compareStudentRecord(const void* voidA, const void* voidB)
{
	studentRecord* recordA = (studentRecord*)voidA;
	studentRecord* recordB = (studentRecord*)voidB;
	return recordA->studentID() - recordB->studentID();
}

class studentCollection
{
private:
	std::vector<studentRecord> list; 
	int interpolationSearch(int target, int low, int high);
	int length();
public:
	void addRecord(studentRecord newStudent);
	double averageRecord();
	void displayRecords();
	int findIndex(int target);

};

void studentCollection::addRecord(studentRecord newStudent)
{
	list.push_back(newStudent);
}

void studentCollection::displayRecords()
{
	for (studentRecord l : list)
		l.displayRecord();
}


double studentCollection::averageRecord()
{
	int count = 0;
	double sum = 0;
	for (studentRecord l : list)
	{
		sum += l.grade();
		count++;
	}
	double average = sum / count;
	return average;
}


int studentCollection::length()
{
	int count = 0;
	for (studentRecord l : list)
		count++;
	return count;
}


int studentCollection::interpolationSearch(int target, int low, int high)
{
	int pos;
	if (low <= high && target >= list[low].studentID() && target <= list[high].studentID())
	{
		pos = low + (target - list[low].studentID()) * (high - low) / (list[high].studentID() - list[low].studentID());

		if (list[pos].studentID() == target)
			return pos;

		if (list[pos].studentID() < target)
			return interpolationSearch(target, pos + 1, high);

		if (list[pos].studentID() > target)
			return interpolationSearch(target, low, pos - 1);
	}
	return -1;
}


int studentCollection::findIndex(int target)
{
	int low = 0, high = length() - 1;
	return interpolationSearch(target, low, high);
}


int main(void)
{
	studentCollection studentList;
	studentRecord stu1(100, 1164, "Mai");
	studentRecord stu2(80, 1012, "May");
	studentRecord stu3(60, 2017, "Mayai");
	studentRecord stu4(40, 2809, "Maiya");
	const int LIST_SIZE = 4;
	studentRecord students[LIST_SIZE] = { stu1, stu2, stu3, stu4 };
	qsort(students, LIST_SIZE, sizeof(studentRecord), compareStudentRecord);
	for (int i = 0; i < 4; i++)
		studentList.addRecord(students[i]);
	studentList.displayRecords();
	int x = stu3.studentID();
	int index = studentList.findIndex(x) + 1;
	cout << "Target: " << x << " is at position " << index << '\n';


	return 0;
}

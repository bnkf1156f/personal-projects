/*
                            PROJECT NAME:SV Academic Data Search Engine!
Text Files:
1. Attendance and marks saved according to name, student id (for the teacher and student feasibility)
2. Fee Structure saved according to the record no only (for admin and student feasibility)
3. Student Feedback File.

Therefore, the student requires both the record no(confidential) and the student id to see his/her records.
Addition of the student will be done by admin only (will add fee, fee status, record no, student id, student name) 
and the teacher is required to have the student's id so she can add the whole course's details.

limitations:
  1. only three courses are to be given to each student.
  2. only admin will delete the record of student.
  3. student is not allowed to see max or min marks in any course.
*/

//****************************LIBRARIES*************************************************
//#include <bits/stdc++.h> 
#include <iostream>
#include <fstream>
#include <iomanip>
#include <ctime>
#include <string>
#include <cctype>
#include <exception>
#include <conio.h>
using namespace std;

//****************************CLASSES****************************************************
class course;
class fee_structure;
class student_data;
class teacher;
class admin;
class student;

//***********************GLOBAL VARIABLES/COUNTERS************************************************
int courseissues=5;
int feesaffordissues=10;
int recssaved=0; //to take the count of records saved
string phrase, command, access; //access remains unchanged throughout the program

//*********************FUNCTION PROTOTYPES*********************************************
void mainscreen();
void sleep(int);
void title();
void timeshow();
void loginpage();
void initializefromfiles();
void commands();
string tolowercase(string);
void studentworks(int);
void teacherworks(int);
void adminworks(int);
void storedataback();
float pointchecker(float);

//****************************CLASSES' DEFINATION*****************************************
/*no setters used in the classes as the classes who need access, are friends and the student shouldn't have the access to change the data in any way as through inheritance, the setters
are also inherited which might give access to the student to manipulate the data.*/
class course{
	private:
		string course_name;
		float achieved_score;
		float attendance;
		int credit;
	public:
		course(){
			achieved_score=0;
			attendance=0;
			credit=0;
		}
		course(string na, float acs, float at, int cr){
			course_name=na; achieved_score=acs; attendance=at; credit=cr;
		}
		float getachievedscore(){
			return achieved_score;
		}
		float getattendance(){
			return attendance;
		}
		int getcreditofcourse(){
			return credit;
		}
		string getnameofcourse(){
			return course_name;
		}
		friend class student_data;
		friend void storedataback();
		friend class teacher;
		friend void initializefromfiles();
		friend class admin; 
		~course(){
		}
};

class fee_structure{
	private:
		string record_no;
		string fees; //to incorporate big numbers of fees the string is used instead
		bool fee_paid;
	public:
		fee_structure(){
			fees="0";
			fee_paid=1; //assumed that it is paid at first
		}
		fee_structure(string id, string fee, bool paid):record_no(id),fees(fee),fee_paid(paid){
		}
		fee_structure(fee_structure &obj){
			record_no=obj.record_no;
			fees=obj.fees;
			fee_paid=obj.fee_paid;
		}
		string getrecordno(){
			return record_no;
		}
		string getfees(){
			return fees;
		}
		bool getfeestatus(){
			return fee_paid;
			
		}
		virtual void viewdata() const{
			cout<<"Record No: "<<record_no<<"\nFees: PKR "<<fees<<"\nFee Status: "<<fee_paid<<endl;
		}
		friend class admin;
		friend void initializefromfiles();
		friend void storedataback();
		~fee_structure(){
		}
};

class student_data{
	private:
		string std_id;
		string std_name;
		course subjects[3];
		float gpa;
	public:
		student_data(){
			int i;
			for (i=0; i<3; i++){
				subjects[i].achieved_score=0;
				subjects[i].attendance=0;
				subjects[i].credit=0;
			}
			gpa=0;
		}
		student_data(string id, string name){
			std_id=id;
			std_name=name;
			int i;
			for (i=0; i<3; i++){
				subjects[i].achieved_score=0;
				subjects[i].attendance=0;
				subjects[i].credit=0;
			}
			gpa=0;
		}
		student_data(string id, string name, string c1name, float c1avscore, float c1att, int c1credit, string c2name, float c2avscore, float c2att, int c2credit, string c3name, float c3avscore, float c3att, int c3credit){
			std_id=id;
			std_name=name;
			subjects[0].course_name=c1name;
			subjects[0].achieved_score=c1avscore;
			subjects[0].attendance=c1att;
			subjects[0].credit=c1credit;
			subjects[1].course_name=c2name;
			subjects[1].achieved_score=c2avscore;
			subjects[1].attendance=c2att;
			subjects[1].credit=c2credit;
			subjects[2].course_name=c3name;
			subjects[2].achieved_score=c3avscore;
			subjects[2].attendance=c3att;
			subjects[2].credit=c3credit;
			gpacalculator();
		}
		student_data(string id, string name, course &ob1, course &ob2, course &ob3){
			std_id=id;
			std_name=name;
			subjects[0].course_name=ob1.course_name;
			subjects[0].achieved_score=ob1.achieved_score;
			subjects[0].attendance=ob1.attendance;
			subjects[0].credit=ob1.credit;
			subjects[1].course_name=ob2.course_name;
			subjects[1].achieved_score=ob2.achieved_score;
			subjects[1].attendance=ob2.attendance;
			subjects[1].credit=ob2.credit;
			subjects[2].course_name=ob3.course_name;
			subjects[2].achieved_score=ob3.achieved_score;
			subjects[2].attendance=ob3.attendance;
			subjects[2].credit=ob3.credit;
			gpacalculator();
		}
		string getstudentid(){
			return std_id;
		}
		string getstudentname(){
			return std_name;
		}
		course getcourse1(){
			return subjects[0];
		}
		course getcourse2(){
			return subjects[1];
		}
		course getcourse3(){
			return subjects[2];
		}
		float getgpa(){
			return gpa;
		}
		virtual void viewdata() const{
			int i;
			cout<<"ID: "<<std_id<<"\nName: "<<std_name<<"\nGPA: "<<setprecision(3)<<gpa<<endl;
			cout<<"-------------------------------------------------------------------------------------------------------------------"<<endl;
			cout<<"Course-Name\tMarks\tAttendance\tCredit\n";
			for (i=0; i<3; i++){
				cout<<subjects[i].course_name<<"\t\t"<<subjects[i].achieved_score<<"\t"<<subjects[i].attendance<<"\t\t"<<subjects[i].credit<<endl;
			}
			cout<<"-------------------------------------------------------------------------------------------------------------------"<<endl;
		}
		void gpacalculator(){
			int totalcredits=subjects[0].credit+subjects[1].credit+subjects[2].credit;
			float totalpoints=(pointchecker(subjects[0].achieved_score)*subjects[0].credit)+(pointchecker(subjects[1].achieved_score)*subjects[1].credit)+(pointchecker(subjects[2].achieved_score)*subjects[2].credit);
			gpa=totalpoints/(float)totalcredits;
		}
		friend class teacher;
		friend void initializefromfiles();
		friend void storedataback();
		friend class admin; 
		~student_data(){
		}
};

class student: public student_data, public fee_structure{
	public:
		student(){
		}
		student(string name, string id, string c1name, float c1avscore, float c1att, int c1credit, string c2name, float c2avscore, float c2att, int c2credit, string c3name, float c3avscore, float c3att, int c3credit, string recordno, string fees, bool paid): 
		student_data(id, name, c1name, c1avscore, c1att, c1credit, c2name, c2avscore, c2att, c2credit, c3name, c3avscore, c3att, c3credit), fee_structure(recordno, fees, paid){
		}
		student(string name, string id, course ob1, course ob2, course ob3, string rn, string fees, bool paid):student_data(id, name, ob1, ob2, ob3),fee_structure(rn,fees,paid){
		}
		student(string name, string id, string recordno, string fees, bool paid): student_data(id,name), fee_structure(recordno, fees, paid){
		}
		void viewdata() const{
			cout<<"\n\n\nDisplaying Student's Data=>\n*******************************************************************************************************************"<<endl;
			sleep(3000000);
			student_data::viewdata();
			cout<<"Fee Details=>"<<endl;
			fee_structure::viewdata();
		}
		//checking highest marks' student
		student operator>(student &ob2){
			student ob1(getstudentname(),getstudentid(),getcourse1(),getcourse2(),getcourse3(),getrecordno(),getfees(),getfeestatus());
			float tot1marks, tot2marks;
			tot1marks=getcourse1().getachievedscore()+getcourse2().getachievedscore()+getcourse3().getachievedscore();
			tot2marks=ob2.getcourse1().getachievedscore()+ob2.getcourse3().getachievedscore()+ob2.getcourse3().getachievedscore();
			if (tot1marks>tot2marks){
				return ob1;
			}
			else{
				return ob2;
			}
		}
		//checking lowest marks' student
		student operator<(student &ob2){
			student ob1(getstudentname(),getstudentid(),getcourse1(),getcourse2(),getcourse3(),getrecordno(),getfees(),getfeestatus());
			float tot1marks, tot2marks;
			tot1marks=getcourse1().getachievedscore()+getcourse2().getachievedscore()+getcourse3().getachievedscore();
			tot2marks=ob2.getcourse1().getachievedscore()+ob2.getcourse3().getachievedscore()+ob2.getcourse3().getachievedscore();
			if (tot1marks<tot2marks){
				return ob1;
			}
			else{
				return ob2;
			}
		}
		void givefeedback(){
			phrase="Feedback mode!";
			command="espeak -v +m5 \""+phrase+"\"";
			const char *charcommand=command.c_str();
			cout<<"\n\n                     ----------------------FEEDBACK----------------------"<<endl;
			system(charcommand);
			cout<<"\n\n"<<getstudentname()<<", Is your family unable to afford the PKR "<<getfees()<<" as each semester fees?\n [y/n]: ";
			cin>>command;
			if (command.substr(0,1)=="Y" || command.substr(0,1)=="y"){
				feesaffordissues++;
			}
			cout<<"\n\n"<<getstudentname()<<", Are you facing course issues: ";
			cin>>command;
			if (command.substr(0,1)=="Y" || command.substr(0,1)=="y"){
				courseissues++;
			}
			cout<<"\n\n"<<getstudentname()<<" , Is there anything additional you want to report: ";
			cin>>command;
			if (command.substr(0,1)=="Y" || command.substr(0,1)=="y"){
				try{
					ofstream fout("student feedback.txt",std::ios_base::app);
					if (!fout){
						throw -1;
					}
					cout<<"\tWrite your all problems separated by ',' in the next line: \n\t";
					cin.ignore();
					getline(cin, command);
					fout<<getstudentid()<<" "<<command<<"."<<endl;
					fout.close();
					phrase="Thank You!";
					command="espeak -v +m5 \""+phrase+"\"";
					const char *charcomman=command.c_str();
					cout<<"\n\n\t\t\t\tTHANK YOU FOR THE FEEDBACK!"<<endl;
					system(charcomman);
				}
				catch(int x){
					cout<<"FeedBack file not found!"<<endl;
				}
			}
		}
		~student(){
		}
};

//****************************GLOBAL DATA Variable*****************************************
student data[30]; //maximum data records stored can be 30 (small-scale)

//****************************CLASSES' DEFINATION CONTINUED****************************
//will add all of the subjects' marks with names too
class teacher{
	private:
		string faculty_no;
	public:
		teacher(string fn):faculty_no(fn){
		}
		teacher(){
			faculty_no="";
		}
		void modifymarks(){
			int i;
			string temp;
			
			phrase="Modification of Marks granted";
			command="espeak -v +m5 \""+phrase+"\"";
			const char *charcommand=command.c_str();
			cout<<"\nRequest For Modification of Students's Marks!"<<endl;
			system(charcommand);
			cout<<"\tEnter the student ID of the student: ";
			cin>>temp;
			for (i=0; i<recssaved; i++){
				if (data[i].std_id==temp){
					data[i].student_data::viewdata();
					D:
					cout<<"\n\nIn which course's marks do you want to change?\n1. "<<data[i].subjects[0].course_name<<"\n2. "<<data[i].subjects[1].course_name<<"\n3. "<<data[i].subjects[2].course_name
					<<"\n4. All"<<"\nEnter your option: ";
					cin>>temp;
					if (tolowercase(temp)==tolowercase(data[i].subjects[0].course_name) || temp=="1"){
						cout<<"Enter the updated marks of "<<data[i].subjects[0].course_name<<": ";
						cin>>data[i].subjects[0].achieved_score;
					}
					else if (tolowercase(temp)==tolowercase(data[i].subjects[1].course_name) || temp=="2"){
						cout<<"Enter the updated marks of "<<data[i].subjects[1].course_name<<": ";
						cin>>data[i].subjects[1].achieved_score;
					}
					else if (tolowercase(temp)==tolowercase(data[i].subjects[2].course_name) || temp=="3"){
						cout<<"Enter the updated marks of "<<data[i].subjects[2].course_name<<": ";
						cin>>data[i].subjects[2].achieved_score;
					}
					else if (tolowercase(temp)=="all" || temp=="4"){
						cout<<"Enter the updated marks of "<<data[i].subjects[0].course_name<<": ";
						cin>>data[i].subjects[0].achieved_score;
						cout<<"Enter the updated marks of "<<data[i].subjects[1].course_name<<": ";
						cin>>data[i].subjects[1].achieved_score;
						cout<<"Enter the updated marks of "<<data[i].subjects[2].course_name<<": ";
						cin>>data[i].subjects[2].achieved_score;
					}
					else{
						cout<<"Invalid Option!";
						goto D;
					}
					data[i].gpacalculator();
					phrase="Modified marks successfully";
					command="espeak -v +m5 \""+phrase+"\"";
					const char *charcomman=command.c_str();
					cout<<"\n\nModification of Students's Marks Successfully!"<<endl;
					system(charcomman);
					return;
				}
			}
			cout<<"Student ID not found!"<<endl;
		}
		void modifyattendance(){
			int i;
			string temp;
			
			phrase="Modification of Attendance granted!";
			command="espeak -v +m5 \""+phrase+"\"";
			const char *charcommand=command.c_str();
			cout<<"\nRequest For Modification of Students's Attendance!"<<endl;
			system(charcommand);
			cout<<"\tEnter the student ID of the student: ";
			cin>>temp;
			for (i=0; i<recssaved; i++){
				if (data[i].std_id==temp){
					data[i].student_data::viewdata();
					C:
					cout<<"\n\nIn which course's attendance do you want to change?\n1. "<<data[i].subjects[0].course_name<<"\n2. "<<data[i].subjects[1].course_name<<"\n3. "<<data[i].subjects[2].course_name
					<<"\n4. All"<<"\nEnter your option: ";
					cin>>temp;
					if (tolowercase(temp)==tolowercase(data[i].subjects[0].course_name) || temp=="1"){
						cout<<"Enter the updated attendance of "<<data[i].subjects[0].course_name<<": ";
						cin>>data[i].subjects[0].attendance;
					}
					else if (tolowercase(temp)==tolowercase(data[i].subjects[1].course_name) || temp=="2"){
						cout<<"Enter the updated attendance of "<<data[i].subjects[1].course_name<<": ";
						cin>>data[i].subjects[1].attendance;
					}
					else if (tolowercase(temp)==tolowercase(data[i].subjects[2].course_name) || temp=="3"){
						cout<<"Enter the updated attendance of "<<data[i].subjects[2].course_name<<": ";
						cin>>data[i].subjects[2].attendance;
					}
					else if (tolowercase(temp)=="all" || temp=="4"){
						cout<<"Enter the updated attendance of "<<data[i].subjects[0].course_name<<": ";
						cin>>data[i].subjects[0].attendance;
						cout<<"Enter the updated attendance of "<<data[i].subjects[1].course_name<<": ";
						cin>>data[i].subjects[1].attendance;
						cout<<"Enter the updated attendance of "<<data[i].subjects[2].course_name<<": ";
						cin>>data[i].subjects[2].attendance;
					}
					else{
						cout<<"Invalid Option!";
						goto C;
					}
					phrase="Modified Attendance successfully!";
					command="espeak -v +m5 \""+phrase+"\"";
					const char *charcomman=command.c_str();
					cout<<"\n\nModification of Students's Attendance Successfully!"<<endl;
					system(charcomman);
					return;
				}
			}
			cout<<"Student ID not found!"<<endl;
		}
		void addstudent_courses(){
			string temp;	
			int i, j;
			
			phrase="Addition of student's course details granted!";
			command="espeak -v +m5 \""+phrase+"\"";
			const char *charcommand=command.c_str();
			cout<<"\nRequest for Adding Student's course details!\n";
			system(charcommand);
			cout<<"\tEnter the student ID of the student (take care of case and spaces): ";
			cin>>temp;
			for (i=0; i<recssaved; i++){
				if (data[i].std_id==temp){
					for (j=0; j<3; j++){
						cout<<"\t\tCourse "<<j+1<<":"<<endl;
						cout<<"\t\t\tName: ";
						cin>>data[i].subjects[j].course_name;
						cout<<"\t\t\tAchieved Score: ";
						cin>>data[i].subjects[j].achieved_score;
						cout<<"\t\t\tAttendance: ";
						cin>>data[i].subjects[j].attendance;
						cout<<"\t\t\tCredit: ";
						cin>>data[i].subjects[j].credit;
					}
					data[i].gpacalculator();
					phrase="Added successfully";
					command="espeak -v +m5 \""+phrase+"\"";
					const char *charcomman=command.c_str();
					cout<<"\n\nAddition of Student's course details successfully!\n";
					system(charcomman);
					return;
				}
			}
			cout<<"Student ID not found!"<<endl;
		}
		void viewallstudentmarks(){
			student maxstd=data[0], minstd=data[0]; //assumed the first student in an array as max and min marks holder
			for (int i=0; i<recssaved; i++){
				maxstd=data[i]>maxstd;
				minstd=data[i]<minstd;
			}
			
			phrase="display student's marks!";
			command="espeak -v +m5 \""+phrase+"\"";
			const char *charcommand=command.c_str();
			cout<<"\n\n              ----------------------STUDENT'S MARKS----------------------"<<endl;
			system(charcommand);
			cout<<"----------------------------------------------------------------------------------------------"<<endl;
			cout<<"Teacher ID: "<<faculty_no<<"\n----------------------------------------------------------------------------------------------"<<endl;
			cout<<"Student ID\tGPA\t\tCourse-Name\tAchieved-Score\tAttendance\tCredit"<<endl;
			cout<<"----------------------------------------------------------------------------------------------"<<endl;
			for (int i=0; i<recssaved; i++){
				cout<<data[i].std_id<<"\t\t"<<setprecision(3)<<data[i].gpa<<"\t\t";
				for (int j=0; j<3; j++){
					cout<<data[i].subjects[j].course_name<<"\t\t"<<data[i].subjects[j].achieved_score<<"\t\t"<<data[i].subjects[j].attendance<<"\t\t"<<data[i].subjects[j].credit
					<<"\n\t\t\t\t";
					if (j==2){
						cout<<endl;
					}
				}
			}
			cout<<"----------------------------------------------------------------------------------------------"<<endl;
			cout<<"MAX GPA: "<<maxstd.getgpa()<<"\t\tMIN GPA: "<<minstd.getgpa()<<endl;
			cout<<"----------------------------------------------------------------------------------------------"<<endl;
		}
		~teacher(){
		}
};

//will add the fee-structure
class admin{
	public:
		admin(){
		}
		void viewmaxmingpa(){
			phrase="view of cumulative gpa granted!";
			command="espeak -v +m5 \""+phrase+"\"";
			const char *charcommand=command.c_str();
			cout<<"\nRequest For View of Max and Min GPA!"<<endl;
			system(charcommand);
			
			student maxstd=data[0], minstd=data[0]; //assumed the first student in an array as max and min marks holder
			for (int i=0; i<recssaved; i++){
				maxstd=data[i]>maxstd;
				minstd=data[i]<minstd;
			}
			cout<<"\n\n\n\n----------------------------------------------------------------------------------------------"<<endl;
			cout<<"MAX GPA: "<<maxstd.getgpa()<<"\t\tMIN GPA: "<<minstd.getgpa()<<endl;
			cout<<"----------------------------------------------------------------------------------------------"<<endl;
		}
		void modifyfeestructure(){
			string temp;
			
			phrase="Modification of Fee details granted!";
			command="espeak -v +m5 \""+phrase+"\"";
			const char *charcommand=command.c_str();
			cout<<"\nRequest For Modification of Students's Fee Details!"<<endl;
			system(charcommand);
			cout<<"\tEnter the Record No of the student: ";
			cin>>temp;
			for (int i=0; i<recssaved; i++){
				if (data[i].record_no==temp){
					data[i].fee_structure::viewdata();
					G:
					cout<<"\n\nSelect the option which needs to be modified\n\t1. Fee Structure.\n\t2. Fee Status.\n\t\tEnter your option: ";
					cin.ignore();
					getline(cin,temp);
					if (temp=="1" || tolowercase(temp)=="fee structure"){
						cout<<"Enter the updated fee structure (in PKR): ";
						cin>>data[i].fees;
					}
					else if (temp=="2" || tolowercase(temp)=="fee status"){
						cout<<"Enter the updated fee status(true or false): ";
						cin>>data[i].fee_paid;
					}
					else{
						cout<<"\n\nInvalid option!"<<endl;
						goto G;
					}
					phrase="Modified fee details successfully!";
					command="espeak -v +m5 \""+phrase+"\"";
					const char *charcomman=command.c_str();
					cout<<"\n\nModification of Students's Fee Details Successfully!"<<endl;
					system(charcomman);
					return;
				}
			}
			cout<<"Student Record Not Found!"<<endl;
		}
		void addnewstudent(){
			string id, name, fees, rn;
			bool feestatus;
			
			phrase="Addition of New Student granted!";
			command="espeak -v +m5 \""+phrase+"\"";
			const char *charcommand=command.c_str();
			cout<<"\nRequest For Addition of New Student!"<<endl;
			system(charcommand);
			cout<<"\tEnter the Student ID: ";
			cin>>data[recssaved].std_id;
			cout<<"\tEnter the Record No: ";
			cin>>data[recssaved].record_no;
			cout<<"\tEnter the Student's Name: ";
			cin>>data[recssaved].std_name;
			cout<<"\tEnter the Fee Structure(semester wise) of the Student: ";
			cin>>data[recssaved].fees;
			data[recssaved].fee_paid=true; //assumed true at first
			recssaved++;
			phrase="Added new student details successfully!";
			command="espeak -v +m5 \""+phrase+"\"";
			const char *charcomman=command.c_str();
			cout<<"\n\n\nAdditions of Students's Details Successfully!"<<endl;
			system(charcomman);
		}
		void viewdefaulterfeestds(){
			int total=0;
			
			phrase="Display student data with unpaid fees!";
			command="espeak -v +m5 \""+phrase+"\"";
			const char *charcommand=command.c_str();
			cout<<"\nDisplaying Records of unpaid fee students!"<<endl;
			system(charcommand);
			for (int i=0; i<recssaved; i++){
				if (data[i].fee_paid==false){
					cout<<"----------------------------------------------------------------------------------------------"<<endl;
					data[i].fee_structure::viewdata();
					cout<<"----------------------------------------------------------------------------------------------"<<endl;
					total++;
				}
			}
			cout<<"\n\nThe total number of students with UNPAID fees are: "<<total<<endl;
		}
		void lowattendancestds(){
			int total=0, low=0;
			
			phrase="Display student data with low attendance!";
			command="espeak -v +m5 \""+phrase+"\"";
			const char *charcommand=command.c_str();
			cout<<"\nDisplaying Records of Low Attendance(<80%)!"<<endl;
			system(charcommand);
			for (int i=0; i<recssaved; i++){
				low=0;
				for (int j=0; j<3; j++){
					if (data[i].subjects[j].attendance<80 && data[i].subjects[j].attendance>0){
						low=1;
					}
				}
				if (low==1){
					data[i].viewdata();
					total++;
				}
			}
			cout<<"\n\nThe total number of students with LOW Attendance are: "<<total<<endl;
		}
		void deletestudent(){
			string temp;
			
			phrase="Deletion of student granted!";
			command="espeak -v +m5 \""+phrase+"\"";
			const char *charcommand=command.c_str();
			cout<<"\nRequest for the Deletion of Student!"<<endl;
			system(charcommand);
			cout<<"\tEnter your record no: ";
			cin>>temp;
			for (int i=0; i<recssaved; i++){
				if (data[i].record_no==temp){
					if (i==recssaved-1){
						recssaved--;
					}
					else{
						for (int j=i; j<recssaved; j++){
							data[j]=data[j+1];
						}
						recssaved--;
					}
					phrase="Deleted student successfully!";
					command="espeak -v +m5 \""+phrase+"\"";
					const char *charcomman=command.c_str();
					cout<<"\n\nDeletion of Students's Details Successfully!"<<endl;
					system(charcomman);
					return;
				}
			}
			cout<<"Student ID NOT Found!"<<endl;
		}
		void displaystudentissues(){
			string txt;
			
			phrase="Displaying student issues!";
			command="espeak -v +m5 \""+phrase+"\"";
			const char *charcommand=command.c_str();
			cout<<"\nRequest for the Displaying Student Issues!"<<endl;
			system(charcommand);
			cout<<"\n\n\nThe number of students facing the course issues are: "<<courseissues<<"\n\nThe number of students facing the fees affordability issues are: "
			<<feesaffordissues<<"\n\nAdditional Feedback from students(student ids mentioned) are: \n"<<endl;
			ifstream fin("student feedback.txt");
			cout<<"-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------\n"<<endl;
			try{
				if (!fin){
					throw -1;
				}
				while (fin){
					getline(fin,txt);
					cout<<txt<<endl;
				}
			}
			catch(int x){
				if (x==-1){
					cout<<"\n\n\nFeedback File not found!"<<endl;
				}
			}
			fin.close();
			cout<<"-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------"<<endl;
		}
		~admin(){
		}
};

//****************************PASSWORDS************************************
const string stdpswd="std123";
const string adminpswd="admin123";
const string teacherpswd="prof123";

//****************************MAIN*****************************************
int main(){
	int i;
	int option;
	int negchoicesno=0; //to check the no of times the user has chosen the invalid/unavailable option
	
	timeshow();
	command="espeak -v +m5 \""+phrase+"\"";
	const char *charcommand=command.c_str();
	system(charcommand);
	sleep(30000000);
	mainscreen();
	loginpage();
	initializefromfiles();
	commands();
	B:
	if (negchoicesno>3){ //if user seems to have no idea about commands then will be shown the commands' list once/again
		commands();
	}
	system("CLS");
	timeshow();
	title();
	phrase="Enter number of command";
	command="espeak -v +m5 \""+phrase+"\"";
	const char *charcomma=command.c_str();
	cout<<"\n\n\n\n\n\nEnter the chosen command no: ";
	system(charcomma);
	cin>>option;
	if (access=="student"){
		if (option<=0 || option>3){
			cout<<"\n\nINVALID COMMAND!";
			sleep(30000009);
			system("CLS");
			negchoicesno++;
			goto B;
		}
		else{
			studentworks(option);
		}
	}
	else if (access=="teacher"){
		if (option<=0 || option>5){
			cout<<"\n\nINVALID COMMAND!";
			sleep(30000009);
			system("CLS");
			negchoicesno++;
			goto B;
		}
		else{
			teacherworks(option);
		}
	}
	else if (access=="admin"){
		if (option<=0 || option>8){
			cout<<"\n\nINVALID COMMAND!";
			sleep(30000009);
			system("CLS");
			negchoicesno++;
			goto B;
		}
		else{
			adminworks(option);
		}
	}
	
	system("CLS");
	timeshow();
	title();
	cout<<"\n\n\n\n\n\n\n\n\n\n\n\t\t\t\t\t\tTHANK YOU!"<<endl;
}

//******************FUNCTION DEFINATIONS************************************

//---------------------------TO LOWER CASE FUNCTION-----------------------
string tolowercase(string str){
	int i;
	for (i=0; i<str.length(); i++){
		str[i]=tolower(str[i]);
	}
	return str;
}

//---------------------------TIME SHOW-----------------------------
void timeshow(){
	string days[]={"Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"};
	string numdesc[]={"th", "st", "nd", "rd", "th", "th", "th", "th", "th", "th"};
	string monthdesc[]={"January", "February", "March", "April", "May", "June", "July", "August", "September", "October", "November", "December"};
	cout<<boolalpha; //check it
	time_t now=time(0);
	tm*ltm=localtime(&now);
	if (ltm->tm_hour<12){
		phrase="Good Morning";
	}
	else if(ltm->tm_hour>=12){
		if(ltm->tm_hour>16){
			phrase="Good Evening";
		}
		else{
			phrase="Good Afternoon";
		}
	}
	cout<<monthdesc[ltm->tm_mon];
	cout<<" "<<ltm->tm_mday<<numdesc[ltm->tm_mday%10];
	cout<<" "<<ltm->tm_year+1900;
	if (days[ltm->tm_wday]=="Monday"){
		cout<<"  Sunday";
	}
	else{
		cout<<"  "<<days[ltm->tm_wday-1];
	}
	phrase=phrase+" Ma'am/Sir";
	cout<<"\t\t\t"<<phrase<<endl;
	cout<<"Time:- "<<( ltm->tm_hour<=12?ltm->tm_hour:ltm->tm_hour-12);
	cout<<" : "<<ltm->tm_min<<(ltm->tm_hour<12?" Am":" Pm")<<endl;
}

//----------------------------SLEEP--------------------------------
void sleep(int size){
	int i;
	for (i=0; i<size; i++){
	}
}

//---------------------------MAINSCREEN-----------------------------
void mainscreen(){
	string text;
	
	phrase="Enter any key to start";
	command="espeak -v +m5 \""+phrase+"\"";
	const char *charcommand=command.c_str();
	cout<<"\n\n\n\n\n\n\n\n\n\t\t\t\tEnter any key to start the SV ACADEMIC DATA SEARCH ENGINE!";
	system(charcommand);
	getch();
	system("CLS");
	system("COLOR E0");
	timeshow();
	phrase="WELCOME TO THE ACADEMIC SEARCH ENGINE";
	command="espeak -v +m5 \""+phrase+"\"";
	const char *charcomman=command.c_str();
	cout<<"\nWELCOME TO THE ACADEMIC SEARCH ENGINE!\n"<<endl;
	system(charcomman);
	
	ifstream myfile("mainscreen.txt");
	try{
		if (!myfile){
			throw -1;
		}
		while (myfile){
			getline(myfile,text);
			sleep(3000000);
			cout<<text<<endl;
		}
		myfile.close();
	}
	catch(int x){
		cout<<"Mainscreen file not found!";
	}
	system("pause");
	system("CLS");
}

//---------------------------TITLE-------------------------------
void title(){
	system("COLOR F5");
	cout<<"........................................................................................................................\n\t\t\t\t\tACADEMIC DATA SEARCH ENGINE\n"<<
	"........................................................................................................................"<<endl;
}

//-------------------------LOGIN PAGE------------------------- 
void loginpage(){
	string post, pswd;
	A:
	timeshow();
	title();
	sleep(30000000);
	phrase="LOGIN HERE";
	command="espeak -v +m5 \""+phrase+"\"";
	const char *charcommand=command.c_str();
	sleep(30000000);
	cout<<"\n\n\n\n\n\n\n\n\n\n\n\t\t****************************************************************************************\n\t\t*\t\t\t\t\tLOGIN PAGE\t\t\t\t       *"<<
	"\n\t\t****************************************************************************************"<<endl;
	system(charcommand);
	cout<<"\n\n\n\n(take care of spaces plz)\nENTER YOUR LOGIN POST: ";
	getline(cin,post);
	cout<<"(take care of spaces and case plz)\nENTER YOUR PASSWORD: ";
	getline(cin,pswd);
	post=tolowercase(post); //to make sure that due to different case, the program doesn't confuse
	if ((post=="teacher" && pswd==teacherpswd) || (post=="student" && pswd==stdpswd) || (post=="admin" && pswd==adminpswd)){
		access=post;
		phrase="access verified! opening in "+access+" mode";
		command="espeak -v +m5 \""+phrase+"\"";
		const char *charcomman=command.c_str();
		cout<<"\nAccess of "+access+" mode!";
		system(charcomman);
		system("CLS");
	}
	else{
		phrase="INVALID ACCESS! try again";
		command="espeak -v +m5 \""+phrase+"\"";
		const char *charcomman=command.c_str();
		cout<<"\nINVALID PASSWORD OR LOGIN POST! TRY AGAIN.";
		system(charcomman);
		system("CLS");
		goto A;
	}
}

//------------------------INITIALIZATION FROM FILES-------------------------
void initializefromfiles(){
	int i=0;
	string rn, id, name, c1name, c2name, c3name, fee;
	float c1marks, c1att, c2marks, c2att, c3marks, c3att;
	int c1credit, c2credit, c3credit;
	bool status;
	
	ifstream fin, fin2;
	fin.open("fee_structure of each student.txt",ios::in);
	fin2.open("marks and attendance in each course.txt",ios::in);
	if (!fin || !fin2){
		cout<<"FILE NOT FOUND!";
	}
	else{
		fin.seekg(0); //to make sure that program always starts redaing from the beginning
		fin2.seekg(0); //to make sure that program always starts redaing from the beginning
		fin>>rn>>fee>>status;
		fin2>>id>>name>>c1name>>c1marks>>c1att>>c1credit>>c2name>>c2marks>>c2att>>c2credit>>c3name>>c3marks>>c3att>>c3credit;
		while (fin || fin2){
			data[recssaved].record_no=rn;
			data[recssaved].fees=fee;
			data[recssaved].fee_paid=status;
			data[recssaved].std_id=id;
			data[recssaved].std_name=name;
			data[recssaved].subjects[0].course_name=c1name;
			data[recssaved].subjects[0].achieved_score=c1marks;
			data[recssaved].subjects[0].attendance=c1att;
			data[recssaved].subjects[0].credit=c1credit;
			data[recssaved].subjects[1].course_name=c2name;
			data[recssaved].subjects[1].achieved_score=c2marks;
			data[recssaved].subjects[1].attendance=c2att;
			data[recssaved].subjects[1].credit=c2credit;
			data[recssaved].subjects[2].course_name=c3name;
			data[recssaved].subjects[2].achieved_score=c3marks;
			data[recssaved].subjects[2].attendance=c3att;
			data[recssaved].subjects[2].credit=c3credit;
			data[recssaved].gpacalculator();
			recssaved++;
			fin>>rn>>fee>>status;
			fin2>>id>>name>>c1name>>c1marks>>c1att>>c1credit>>c2name>>c2marks>>c2att>>c2credit>>c3name>>c3marks>>c3att>>c3credit;
		}
	}
	fin.close();
	fin2.close();
}

//------------------------DETAILS SHOW-------------------------
void commands(){
	system("CLS");
	timeshow();
	title();
	phrase="Commands List";
	command="espeak -v +m5 \""+phrase+"\"";
	const char *charcommand=command.c_str();
	cout<<"\n\n                       ----------------------COMMANDS----------------------"<<endl;
	system(charcommand);
	//commands will be shown according to the access type
	if (access=="student"){
		cout<<"\n\n                           1. Display of Academic Record.\n";
		cout<<"                           2. Give Feedback on Policies and Fees' Affordability.\n";
		cout<<"                           3. Open Flex.\n\n\n\n";
	}
	else if (access=="teacher"){
		cout<<"\n\n                           1. Display of Academic Records.(with highest and lowest cumulative gpa.)\n";
		cout<<"                           2. Modify Student's Attendance.\n";
		cout<<"                           3. Modify Student's Marks.\n";
		cout<<"                           4. Add Student's Course Details.\n";
		cout<<"                           5. Open Flex.\n\n\n\n";
	}
	else if (access=="admin"){
		cout<<"\n\n                           1. Display of Academic Cumlative Records (with highest and lowest cumulative gpa.)\n";
		cout<<"                           2. Modify the Fee Structure Records.\n";
		cout<<"                           3. Add New Student.\n";
		cout<<"                           4. Display Defaulter Fee Students.\n";
		cout<<"                           5. Display Low Attendance Students.\n";
		cout<<"                           6. Display Student Problems Section.\n";
		cout<<"                           7. Delete Student Record.\n";
		cout<<"                           8. Open Flex.\n\n\n\n";
	}
	system("pause");
}

//------------------------POINTS CALCULATOR-------------------------
float pointchecker(float score){
	if (score>=86 && score<=100){
		return 4.0;
	}
	else if(score>=80){
		return 3.67;
	}
	else if(score>=75){
		return 3.33;
	}
	else if(score>=70){
		return 3.0;
	}
	else if(score>=65){
		return 2.67;
	}
	else if(score>=60){
		return 2.33;
	}
	else if(score>=55){
		return 2.0;
	}
	else{
		return 0;
	}
}

//------------------------STUDENT WORKS FUNCTION-------------------------
void studentworks(int option){
	string id, rn, temp;
	int i;
	
	system("CLS");
	timeshow();
	title();
	F:
	cout<<"\n\n\n\n\n(make sure of the spaces and case)\nEnter Student ID: ";
	cin>>id;
	cout<<"Enter Record No: ";
	cin>>rn;
	E:
	for (i=0; i<recssaved; i++){
		if (id==data[i].getstudentid() && rn==data[i].getrecordno()){
			switch(option){
				case 1:
					system("CLS");
					timeshow();
					title();
					data[i].viewdata();
					break;
				case 2:
					system("CLS");
					timeshow();
					title();
					data[i].givefeedback();
					break;
				case 3:
					string url="start https://flexstudent.nu.edu.pk/Login";
					system(string(url).c_str());
					break;
			}
			break;
		}
	}
	if (i==recssaved){
		cout<<"\n\n\n\n\n\n\n\t\t\t\tStudent Not Found!"<<endl;
		cout<<"\n\n\nDo you want try again. [y/n]: ";
		cin>>temp;
		if (temp.substr(0,1)=="Y" || temp.substr(0,1)=="y"){
			goto F;
		}
		else{
			return;
		}
	}
	system("pause");
	system("CLS");
	timeshow();
	title();
	cout<<"\n\n\nDo you want to perform any other task. [y/n]: ";
	cin>>temp;
	if (temp.substr(0,1)=="Y" || temp.substr(0,1)=="y"){
		commands();
		system("CLS");
		timeshow();
		title();
		phrase="Enter number of command";
		command="espeak -v +m5 \""+phrase+"\"";
		const char *charcommand=command.c_str();
		cout<<"\n\n\n\n\n\nEnter the chosen command no: ";
		system(charcommand);
		cin>>option;
		goto E;
	}
}

//------------------------TEACHER WORKS FUNCTION-------------------------
void teacherworks(int option){
	string temp, facultyno;
	int i;
	
	system("CLS");
	timeshow();
	title();
	cout<<"\n\n\n\n\nEnter your faculty no(space for N/A): ";
	cin>>facultyno;
	teacher ob(facultyno);
	E:
	switch(option){
		case 1:
			system("CLS");
			timeshow();
			title();
			ob.viewallstudentmarks();
			break;
		case 2:
			system("CLS");
			timeshow();
			title();
			ob.modifyattendance();
			break;
		case 3:
			system("CLS");
			timeshow();
			title();
			ob.modifymarks();
			break;
		case 4:
			system("CLS");
			timeshow();
			title();
			ob.addstudent_courses();
			break;
		case 5:
			string url="start https://flexstudent.nu.edu.pk/Login";
			system(string(url).c_str());
			break;
	}
	system("pause");
	system("CLS");
	timeshow();
	title();
	cout<<"\n\n\nDo you want to perform any other task. [y/n]: ";
	cin>>temp;
	if (temp.substr(0,1)=="Y" || temp.substr(0,1)=="y"){
		commands();
		system("CLS");
		timeshow();
		title();
		phrase="Enter number of command";
		command="espeak -v +m5 \""+phrase+"\"";
		const char *charcommand=command.c_str();
		cout<<"\n\n\n\n\n\nEnter the chosen command no: ";
		system(charcommand);
		cin>>option;
		goto E;
	}
	storedataback();
}

//------------------------ADMIN WORKS FUNCTION-------------------------
void adminworks(int option){
	string temp, facultyno;
	int i;
	
	system("CLS");
	timeshow();
	title();
	admin ob;
	E:
	switch(option){
		case 1:
			system("CLS");
			timeshow();
			title();
			ob.viewmaxmingpa();
			break;
		case 2:
			system("CLS");
			timeshow();
			title();
			ob.modifyfeestructure();
			break;
		case 3:
			system("CLS");
			timeshow();
			title();
			ob.addnewstudent();
			break;
		case 4:
			system("CLS");
			timeshow();
			title();
			ob.viewdefaulterfeestds();
			break;
		case 5:
			system("CLS");
			timeshow();
			title();
			ob.lowattendancestds();
			break;
		case 6:
			system("CLS");
			timeshow();
			title();
			ob.displaystudentissues();
			break;
		case 7:
			system("CLS");
			timeshow();
			title();
			ob.deletestudent();
			break;
		case 8:
			string url="start https://flexstudent.nu.edu.pk/Login";
			system(string(url).c_str());
			break;
	}
	system("pause");
	system("CLS");
	timeshow();
	title();
	cout<<"\n\n\nDo you want to perform any other task. [y/n]: ";
	cin>>temp;
	if (temp.substr(0,1)=="Y" || temp.substr(0,1)=="y"){
		commands();
		system("CLS");
		timeshow();
		title();
		phrase="Enter number of command";
		command="espeak -v +m5 \""+phrase+"\"";
		const char *charcommand=command.c_str();
		cout<<"\n\n\n\n\n\nEnter the chosen command no: ";
		system(charcommand);
		cin>>option;
		goto E;
	}
	
	storedataback();
}

//------------------------STORE DATA BACK FUNCTION-------------------------
void storedataback(){
	ofstream fout("marks and attendance in each course dup.txt"), fout2("fee_structure of each student dup.txt");
	for (int i=0; i<recssaved; i++){
		fout<<data[i].std_id<<" "<<data[i].std_name<<" ";
		for (int j=0; j<3; j++){
			fout<<data[i].subjects[j].course_name<<" "<<data[i].subjects[j].achieved_score<<" "<<data[i].subjects[j].attendance<<" "<<data[i].subjects[j].credit<<" ";
		}
		fout<<endl;
		fout2<<data[i].record_no<<" "<<data[i].fees<<" "<<data[i].fee_paid<<endl;
	}
	fout.close();
	fout2.close();
}












/*
								BUDGET CONTROL SYSTEM (SMALL BUSINESSES)
TEXT FILES:
1. Revenues and Expenses of three months stored. Data stored in a format:
	Service_Revenue Extra_Revenue(earned in other forms) Food_Expense Utilities_Expense Salary_Expense 
	Supplies_Expense Rent_Expense Machinery_Depreciation_Expense Assets_Depreciation_Expense Insurance_Expense 
	
	Three months data will be stored as per the format above in the text file.
The data will be retrieved as an object of the class and then the operations will be performed accordingly.
*/

//*******************************LIBRARIES**********************************************
//#include <bits/stdc++.h> 
#include <iostream>
#include <fstream>
#include <string>
#include <conio.h>
using namespace std;

//************************GLOBAL VARIABLES***********************************
string comp_name;

//***************************FUNCTIONS PROTYPES*****************************************
void mainscreen();
void sleep(int size);
void title();
void retrievedatafromfiles();
void currentworking();
string uppercase(string str);
void detailedanalysis();
void endprog();
double maxfind(double n1, double n2, double n3, double n4);
void futuretips();

//*******************************CLASSES************************************************
class userdata{
	double ser_rev;
	double ext_rev;
	double food_exp;
	double utility_exp;
	double sal_exp;
	double sup_exp;
	double rent_exp;
	double mach_dep_exp;
	double asset_dep_exp;
	double ins_exp;
	string date;
	public:
		userdata():ser_rev(0),ext_rev(0),food_exp(0),utility_exp(0),sal_exp(0),sup_exp(0),rent_exp(0),mach_dep_exp(0),asset_dep_exp(0),ins_exp(0),date(""){
			
		}
		userdata(userdata &obj){
			ser_rev=obj.ser_rev;
			ext_rev=obj.ext_rev;
			food_exp=obj.food_exp;
			utility_exp=obj.utility_exp;
			sal_exp=obj.sal_exp;
			sup_exp=obj.sup_exp;
			rent_exp=obj.rent_exp;
			mach_dep_exp=obj.mach_dep_exp;
			asset_dep_exp=obj.asset_dep_exp;
			ins_exp=obj.ins_exp;
			date=obj.date;
		}
		userdata(double ser_rev,double ext_rev,double food_exp,double utility_exp,double sal_exp,double sup_exp,double rent_exp,double mach_dep_exp,double asset_dep_exp,double ins_exp,string date){
			this->ser_rev=ser_rev;
			this->ext_rev=ext_rev;
			this->food_exp=food_exp;
			this->utility_exp=utility_exp;
			this->sal_exp=sal_exp;
			this->sup_exp=sup_exp;
			this->rent_exp=rent_exp;
			this->mach_dep_exp=mach_dep_exp;
			this->asset_dep_exp=asset_dep_exp;
			this->ins_exp=ins_exp;
			this->date=date;
		}
		void display(){
			cout<<ser_rev<<" "<<ext_rev<<" "<<food_exp<<" "<<utility_exp<<" "<<sal_exp<<" "<<sup_exp<<" "<<rent_exp<<" "<<mach_dep_exp<<" "<<asset_dep_exp
			    <<" "<<ins_exp<<endl;
		}
		void income_statement(string date){
			this->date=date;
			cout<<"\n\t\t\t\t~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~"
			    <<"\n\t\t\t\t                      "<<comp_name
			    <<"\n\t\t\t\t                     INCOME STATEMENT"
			    <<"\n\t\t\t\t                Month Ended "<<date
				<<"\n\t\t\t\t~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~";
			cout<<"\n\n\n\t\t\tRevenues:\n\t\t\t\tService Revenue\t\t\t\t\t"<<ser_rev
				<<"\n\t\t\t\tAdditional Revenue\t\t\t\t"<<ext_rev
				<<"\n\t\t\t\t  Total Revenues\t\t\t\t$"<<ser_rev+ext_rev
				<<"\n\n\n\t\t\tExpenses:\n\t\t\t\tFood Expense\t\t\t\t"<<food_exp
				<<"\n\t\t\t\tUtilities Expense\t\t\t"<<utility_exp
				<<"\n\t\t\t\tSalaries Expense\t\t\t"<<sal_exp
				<<"\n\t\t\t\tSupplies Expense\t\t\t"<<sup_exp
				<<"\n\t\t\t\tRent Expense\t\t\t\t"<<rent_exp
				<<"\n\t\t\t\tMachinery Depreciation Expense\t\t"<<mach_dep_exp
				<<"\n\t\t\t\tAssets Depreciation Expense\t\t"<<asset_dep_exp
				<<"\n\t\t\t\tInsurance Expense\t\t\t"<<ins_exp
				<<"\n\t\t\t\t  Total Expenses\t\t\t\t$("<<food_exp+utility_exp+sal_exp+sup_exp+rent_exp+mach_dep_exp+asset_dep_exp+ins_exp<<")\n\n"
				<<"\t\t\tNet Income\t\t\t\t\t\t$"<<(ser_rev+ext_rev)-(food_exp+utility_exp+sal_exp+sup_exp+rent_exp+mach_dep_exp+asset_dep_exp+ins_exp)
				<<"\n\n\n\n";
		}
		double netincome(){
			return (ser_rev+ext_rev)-(food_exp+utility_exp+sal_exp+sup_exp+rent_exp+mach_dep_exp+asset_dep_exp+ins_exp);
		}
		double totalrevs(){
			return (ser_rev+ext_rev);
		}
		double totalexps(){
			return (food_exp+utility_exp+sal_exp+sup_exp+rent_exp+mach_dep_exp+asset_dep_exp+ins_exp);
		}
		~userdata(){
		}
		friend void retrievedatafromfiles();
		friend void currentworking();
		friend void detailedanalysis();
		friend void futuretips();
};

//************************GLOBAL VARIABLES***********************************
userdata history[3];
userdata current;

//********************************MAIN**************************************************
int main(){
	string choice;
	bool hisavailable;
	
	mainscreen();
	title();
	cout<<"Please enter your company name to address official income statement: ";
	getline(cin,comp_name);
	comp_name=uppercase(comp_name);
	cout<<"\n\n\n\n\t\t\t\t\tWelcome \""<<comp_name<<"\" to our System!\n\t\tWe are glad you have chosen us, and we are ready to help you in monitoring your tight budget."
	<<"\nWe also provide future tips and comments by carefully analyzing your 3 months history (stored on our system) and your current earnings and spendings.";
	cout<<"\n\n\n\n\nDo you want to retrieve your history of 3 months [y/n]: ";
	getline(cin,choice);
	if (choice.substr(0,1)=="Y" || choice.substr(0,1)=="y"){
		retrievedatafromfiles();
		hisavailable=true;
	}
	else{
		hisavailable=false;
		cout<<"\n\n\n";
	}
	currentworking();
	
	system("cls");
	title();
	bool showanalysis=true; //assumed that analysis will be shown.
	cout<<"\t\t\t\t\t\t     REQUEST FOR DETAILED ANALYSIS.\n\n\n\n\t\t\t\tTo Proceed, we need the "<<comp_name<<"'s 3 months history.\n"
	<<"\tDetails: We will analyze and compare your current data with the average of 3 months' data of each category.\n\tThen accordingly, will advise "
	<<"on future tips so that the company can produce profitable results in future.\n\n"<<endl;
	getch();
	
	//check that the user first allowed for retrieval of history or not, and if not then ask again
	
	if (hisavailable==false){
		cout<<"\tUnfortunately, we are unable to find any "<<comp_name<<"'s history.\n\tDo you want to retrieve your history [y/n]: ";
		cin>>choice;
		if (choice.substr(0,1)=="Y" || choice.substr(0,1)=="y"){
			retrievedatafromfiles();
		}
		else{
			cout<<"\n\n\t\tSorry User, without the history, we will not be able to provide detailed analysis!\n\n"<<endl;
			showanalysis=false;
			system("pause");
			endprog();
		}
	}
	
	if (showanalysis==true){
		system("cls");
		title();
		cout<<"\t\t\t\t\tPress any key to request for the summary of the company\n\n"<<endl;
		getch();
		system("cls");
		detailedanalysis();
		futuretips();
		endprog();
	}
}

//***************************FUNCTIONS WORKING********************************************
string uppercase(string str){
	int i;
	for (i=0; i<str.length(); i++){
		str[i]=toupper(str[i]);
	}
	return str;
}

void sleep(int size){
	int i;
	for (i=0; i<size; i++){
	}
}

void mainscreen(){
	cout<<"\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\t\t\t\t\t\t\t\t\t\t\t\tEnter any key to start!";
	getch();
	system("CLS");
	system("COLOR F5");
	cout<<"\n\n\n\n\n\n\n\n\n\n\n\n\t\t\t\t\t\t\t\t"<<
	"***********************************************************************\n\t\t\t\t\t\t\t\t";
    sleep(30000000);
	cout<<"***********************************************************************\n\t\t\t\t\t\t\t\t";
	sleep(30000000);
	cout<<"**                                                                   **\n\t\t\t\t\t\t\t\t";
	sleep(30000000);
	cout<<"**                                                                   **\n\t\t\t\t\t\t\t\t";
	sleep(30000000);
	cout<<"**                         BUDGET CONTROL                            **\n\t\t\t\t\t\t\t\t";
	sleep(30000000);
	cout<<"**                            SYSTEM                                 **\n\t\t\t\t\t\t\t\t";
	sleep(30000000);
	cout<<"**                                                                   **\n\t\t\t\t\t\t\t\t";
	sleep(30000000);
	cout<<"**                                                                   **\n\t\t\t\t\t\t\t\t";
	sleep(30000000);
	cout<<"**                                                                   **\n\t\t\t\t\t\t\t\t";
	sleep(30000000);
	cout<<"***********************************************************************\n\t\t\t\t\t\t\t\t";
	sleep(30000000);
	cout<<"***********************************************************************\n\n\n\n\n\n\n\n\n\n\n"<<endl;
	system("pause");
	system("CLS");
}

void title(){
	system("COLOR F0");
	cout<<"----------------------------------------------------------------------------------------------------------------------------------------------------\n"
	<<"                                                      BUDGET CONTROL SYSTEM                                                                          \n"
    <<"----------------------------------------------------------------------------------------------------------------------------------------------------\n\n\n";
	
}

void retrievedatafromfiles(){
	ifstream infile;
	infile.open("user_data.txt",ios::in);
	if (!infile){
		cout<<"\n\n\nUser history not found!\nPlease check that the file exists!";
		return;
	}
	int i=0;
	infile.seekg(0);
	infile>>history[i].ser_rev>>history[i].ext_rev>>history[i].food_exp>>history[i].utility_exp>>history[i].sal_exp>>history[i].sup_exp>>history[i].rent_exp
	>>history[i].mach_dep_exp>>history[i].asset_dep_exp>>history[i].ins_exp;
	i++;
	while (infile && i<3){
		infile>>history[i].ser_rev>>history[i].ext_rev>>history[i].food_exp>>history[i].utility_exp>>history[i].sal_exp>>history[i].sup_exp
		>>history[i].rent_exp>>history[i].mach_dep_exp>>history[i].asset_dep_exp>>history[i].ins_exp;
		i++;
	}
	cout<<"\n\n\t\t\t\t\t   HISTORY OF USER (3 MONTHS) RETRIEVED SUCCESSFULLY!\n\n\n"<<endl;
	system("pause");
	system("cls");
	
	string choice;
	title();
	cout<<"Press 'Y' to display the income statements of previous months (with short analysis): ";
	cin>>choice;
	if (choice.substr(0,1)=="Y" || choice.substr(0,1)=="y"){
		string date[3]={"31st October 2022", "31st September 2022", "31st August 2022"};
		system("CLS");
		title();
		for (int i=0; i<3; i++){
			history[i].income_statement(date[i]);
			if (history[i].netincome()>0){
				cout<<"\n\t\t\t\tAnalysis: The "<<comp_name<<" made a PROFIT this month.";
			}
			else if (history[i].netincome()<0){
				cout<<"\n\t\t\t\tAnalysis: The "<<comp_name<<" remained in LOSS this month.";
			}
			else{
				cout<<"\n\t\t\t\tAnalysis: The "<<comp_name<<" remained in tight budget this month.";
			}
			cout<<"\n\n\n";
		}
		system("pause");
	}
}

void currentworking(){
	double temp;
	bool check;
	system("CLS");
	title();
	cout<<"\t\t\t\t\t\t     Request For Current Data!\n\n\n";
	cout<<"\tDear User, Enter the following information(in dollars): \n\t\tService Revenue: ";
	cin>>temp;
	current.ser_rev=temp;
	cout<<"\n\t\tExtra Revenue: ";
	cin>>temp;
	current.ext_rev=temp;
	cout<<"\n\t\tFood Expense: ";
	cin>>temp;
	current.food_exp=temp;
	cout<<"\n\t\tUtility Expense: ";
	cin>>temp;
	current.utility_exp=temp;
	cout<<"\n\t\tSalary Expense: ";
	cin>>temp;
	current.sal_exp=temp;
	cout<<"\n\t\tSupplies Expense: ";
	cin>>temp;
	current.sup_exp=temp;
	cout<<"\n\t\tRent Expense: ";
	cin>>temp;
	current.rent_exp=temp;
	cout<<"\n\t\tMachinery Depreciation Expense: ";
	cin>>temp;
	current.mach_dep_exp=temp;
	cout<<"\n\t\tAsset Depreciation Expense: ";
	cin>>temp;
	current.asset_dep_exp=temp;
	cout<<"\n\t\tInsurance Expense: ";
	cin>>temp;
	current.ins_exp=temp;
	cout<<"\n\n\n";
	system("pause");
	system("CLS");
	title();
	cout<<"\t\t\t\t\tBRIEF TO "<<comp_name<<" CURRENT FINANCIAL STATUS.\n\n";
	current.income_statement("31st November 2022");
	if (current.netincome()>0){
		cout<<"\n\t\t\t\tAnalysis: The "<<comp_name<<" made a PROFIT this month.";
	}
	else if (current.netincome()<0){
		cout<<"\n\t\t\t\tAnalysis: The "<<comp_name<<" remained in LOSS this month.";
	}
	else{
		cout<<"\n\t\t\t\tAnalysis: The "<<comp_name<<" remained in tight budget this month.";
	}
	cout<<"\n\n\n";
	system("pause");
	system("cls");
}

void detailedanalysis(){
	title();
	cout<<"\n\t\t\t\t\t\tDetailed Progress Report of "<<comp_name<<".\n\n";
	cout<<"\t\t\t\tNet Income=>";
	for (int i=0; i<3; i++){
		cout<<"\n\t\t\t\t\t"<<history[i].date<<": "<<history[i].netincome();
	}
	cout<<"\n\t\t\t\t\t"<<current.date<<": "<<current.netincome();
	double maxincome=maxfind(history[0].netincome(),history[1].netincome(),history[2].netincome(),current.netincome());
	cout<<"\n\t\t\t\t-----------------------------------------------\n\t\t\t\t\tHIGHEST NET INCOME: "<<maxincome<<"\n\n\n";
	cout<<"\t\t\t\tTotal Revenues=>";
	for (int i=0; i<3; i++){
		cout<<"\n\t\t\t\t\t"<<history[i].date<<": "<<history[i].totalrevs();
	}
	cout<<"\n\t\t\t\t\t"<<current.date<<": "<<current.totalrevs();
	double maxrev=maxfind(history[0].totalrevs(),history[1].totalrevs(),history[2].totalrevs(),current.totalrevs());
	cout<<"\n\t\t\t\t-----------------------------------------------\n\t\t\t\t\tHIGHEST TOTAL REVENUE: "<<maxrev<<"\n\n\n";
	cout<<"\t\t\t\tTotal Expenses=>";
	for (int i=0; i<3; i++){
		cout<<"\n\t\t\t\t\t"<<history[i].date<<": "<<history[i].totalexps();
	}
	cout<<"\n\t\t\t\t\t"<<current.date<<": "<<current.totalexps();
	double maxexp=maxfind(history[0].totalexps(),history[1].totalexps(),history[2].totalexps(),current.totalexps());
	cout<<"\n\t\t\t\t-----------------------------------------------\n\t\t\t\t\tHIGHEST TOTAL EXPENSES: "<<maxexp<<"\n\n\n";
	
	double avgexp=(history[0].totalexps()+history[1].totalexps()+history[2].totalexps())/3;
	double avgrev=(history[0].totalrevs()+history[1].totalrevs()+history[2].totalrevs())/3;
	double avgincome=(history[0].netincome()+history[1].netincome()+history[2].netincome())/3;
	cout<<"\t\t\tComparison of current data with the previous 3 months' data=>"<<endl;
	if (avgincome>current.netincome()){
		cout<<"\n\t\t\t\t-The Current Income seems lower than the average of pervious months."<<endl;
	}
	else if (avgincome<current.netincome()){
		cout<<"\n\t\t\t\t-The Current Income seems higher than the average of pervious months."<<endl;
	}
	else{
		cout<<"\n\t\t\t\t-The Current Income is exactly equal to the average income of previous months."<<endl;
	}
	if (avgrev>current.totalrevs()){
		cout<<"\n\t\t\t\t-The Current Revenue(s) seems lower than the average of pervious months."<<endl;
	}
	else if (avgrev<current.totalrevs()){
		cout<<"\n\t\t\t\t-The Current Revenue(s) seems higher than the average of pervious months."<<endl;
	}
	else{
		cout<<"\n\t\t\t\t-The Current Revenue(s) are exactly equal to the average expenses of previous months."<<endl;
	}
	if (avgexp>current.totalexps()){
		cout<<"\n\t\t\t\t-The Current Expenses seems lower than the average of pervious months."<<endl;
	}
	else if (avgexp<current.totalexps()){
		cout<<"\n\t\t\t\t-The Current Expenses seems higher than the average of pervious months."<<endl;
	}
	else{
		cout<<"\n\t\t\t\t-The Current Expenses are exactly equal to the average expenses of previous months."<<endl;
	}
	cout<<"\n\n\n\t\t\t\t\tPress any key to proceed to future tips.";
	getch();
	system("cls");
}

void endprog(){
	system("CLS");
	system("COLOR F5");
	cout<<"\n\n\n\n\n\n\n\n\n\n\t\t\t\t\t\t\t\t"<<
	"***********************************************************************\n\t\t\t\t\t\t\t\t";
    sleep(30000000);
	cout<<"***********************************************************************\n\t\t\t\t\t\t\t\t";
	sleep(30000000);
	cout<<"**                                                                   **\n\t\t\t\t\t\t\t\t";
	sleep(30000000);
	cout<<"**                              THANK YOU                            **\n\t\t\t\t\t\t\t\t";
	sleep(30000000);
	cout<<"**                             FOR CHOOSING                          **\n\t\t\t\t\t\t\t\t";
	sleep(30000000);
	cout<<"**                            BUDGET CONTROL                         **\n\t\t\t\t\t\t\t\t";
	sleep(30000000);
	cout<<"**                               SYSTEM                              **\n\t\t\t\t\t\t\t\t";
	sleep(30000000);
	cout<<"**                                                                   **\n\t\t\t\t\t\t\t\t";
	sleep(30000000);
	cout<<"**                                                                   **\n\t\t\t\t\t\t\t\t";
	sleep(30000000);
	cout<<"***********************************************************************\n\t\t\t\t\t\t\t\t";
	sleep(30000000);
	cout<<"***********************************************************************\n\n\n"<<endl;
	cout<<"                                              \t\t\t\t\tWe hope that this software helped you :)\n\n"<<endl;
	cout<<"                                                       \t\t\t\t\t     Have a good day :)\n\n"<<endl;
}

double maxfind(double n1, double n2, double n3, double n4){
	double max=n1;
	if (max<n2){
		max=n2;
	}
	if (max<n3){
		max=n3;
	}
	if (max<n4){
		max=n4;
	}
	return max;
}

void futuretips(){
	title();
	cout<<"\n\t\t\t\t\t\tFuture Tips on Reducing Expenses.\n\n";
	cout<<"\tWorking: We will analyze each category of expense. Will compare each category's average pervious expense value with the current expense\n"
	<<"\tvalue(excluding depreciation expenses), and if any current expense exceeded average (previous months) expense value then will print accordingly.\n\t\t\t\t\tPress any key to continue.\n\n";
	getch();
	cout<<"\n\n\t\t\tTips on Exceeding Expenses=>"<<endl;
	double avg;
	avg=(history[0].food_exp+history[1].food_exp+history[2].food_exp)/3;
	if (current.food_exp>avg){
		cout<<"\t\t\t\t-The food expenses are exceeding. Try to cut out extra junk food!"<<endl;
	}
	avg=(history[0].utility_exp+history[1].utility_exp+history[2].utility_exp)/3;
	if (current.utility_exp>avg){
		cout<<"\t\t\t\t-The utility expenses are exceeding. Make sure to switch off lights and machinery when not in use!"<<endl;
	}
	avg=(history[0].sal_exp+history[1].sal_exp+history[2].sal_exp)/3;
	if (current.sal_exp>avg){
		cout<<"\t\t\t\t-The salary expenses are exceeding. Review your compensation plan, reduce staff turnover, and automatise tasks!"<<endl;
	}
	avg=(history[0].sup_exp+history[1].sup_exp+history[2].sup_exp)/3;
	if (current.sup_exp>avg){
		cout<<"\t\t\t\t-The supplies expenses are exceeding. Use less Printing, and use online documentation!"<<endl;
	}
	avg=(history[0].rent_exp+history[1].rent_exp+history[2].rent_exp)/3;
	if (current.rent_exp>avg){
		cout<<"\t\t\t\t-The rent expenses are exceeding. Try to find budget friendly property!"<<endl;
	}
	avg=(history[0].ins_exp+history[1].ins_exp+history[2].ins_exp)/3;
	if (current.ins_exp>avg){
		cout<<"\t\t\t\t-The insurance expenses are exceeding. Consider using efficient insurance broker, and also compare rates each year!"<<endl;
	}
	getch();
}




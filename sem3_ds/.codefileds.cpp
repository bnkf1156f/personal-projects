/*
								Huffman Vs RLE Compression
	Will take the input of the string to be compressed, from the file and compress that
	once by huffman and secondly by rle, will compare both compression by 
	comparing the number of bytes taken by each encoded string, and then will display which
	is more efficient.
	Text Files:
	1. Mainscreen.
	2. Text to be compressed.
	
	Assumed that max tree height wont exceed 200
	Also the Run Length Encoding will not work for files as this method only works for 
	repeating characters consecutively therefore it is causing memory problem
	So RLE only works for 2nd option: Input String for compression.
	
	Data Structures Used=>
		Huffman Coding: Binary Tree, Min Heap, object array
		Run-Length Encoding: Linked List
*/

//****************************LIBRARIES*************************************************
#include <iostream>
#include <fstream>
#include <string>
#include <conio.h>
#include <sstream>
#include<stdlib.h>
using namespace std;

//****************************CLASSES**************************************
class huffcharfreq{
	public:
		char character;
		int freq;
		string code;
		int noofbits;
		charfreq(){
			character=' ';
			freq=1;
			code="";
			noofbits=0;
		}
};

class node;
class minheap;
class rlenode;
class linkedlist;

//****************************GLOBAL DATA Variable*************************
string filedata="";
huffcharfreq characters[256];
//to save unique characters (lowercase,uppercase,digits,special characters) from file
int noofchars=0; //to check how many unique characters found

//*********************FUNCTION PROTOTYPES*********************************
void mainscreen();
void title();
void extractstringfromfile(string filename);
void calculatecharsfreq();
void encodehuffmantree();
bool leafcheck(node *n);
minheap* createminheap();
node* buildhuffmantree();
void savehuffmancode(char charac, int arr[], int top);
void printhuffmancodes(node *root, int arr[], int top);
void dofilingwork();
linkedlist run_length_encode(linkedlist l1);
void signoff();

//****************************CLASSES' DEFINATION**************************
class node{
	public:
		char data;
		int freq;
		node *left, *right;
		node(char data, int freq){
			this->data=data;
			this->freq=freq;
			left=NULL;
			right=NULL;
		}
		node (node &n1){
			this->data=n1.data;
			this->freq=n1.freq;
			this->left=n1.left;
			this->right=n1.right;
		}
		~node(){
		}
};

class minheap{
	public:
		int count;
		int capacity;
		//array of pointers
		node** chars;
		minheap(int capacity){
			count=0; //as none saved till now
			this->capacity=capacity;
			chars=new node*[capacity];
		}
		void heapifydown(int index){
			int small=index;
			int left=(2*index)+1;
			int right=(2*index)+2;
			if (left<count && chars[left]->freq<chars[small]->freq){
				small=left;
			}
			if (right<count && chars[right]->freq<chars[small]->freq){
				small=right;
			}
			if (small!=index){
				node *temp=chars[small];
				chars[small]=chars[index];
				chars[index]=temp;
			}
		}
		bool issizeone(){
			if (count==1){
				return true;
			}
			return false;
		}
		node* extractmin(){
			node *minnode=chars[0];
			chars[0]=chars[count-1];
			count--;
			heapifydown(0);
			return minnode;
		}
		void insert(node *newnode){
			count++;
			int i=count-1;
			//find the space for the newnode where its freq is min than child nodes
			while (i>0 && newnode->freq<chars[(i-1)/2]->freq){
				chars[i]=chars[(i-1)/2];
				i=(i-1)/2;
			}
			chars[i]=newnode;
		}
		void buildminheap(){
			int n=count-1;
			for (int i=(n-1)/2; i>=0; i--){
				heapifydown(i);
			}
		}
};

class rlenode{
	public:
		char data;
		rlenode* next;
		rlenode(int data=0){
			this->data=data;
			next=NULL;
		}
};

//linkedlist implementation in RLE
class linkedlist{
	public:
		rlenode* head;
		linkedlist(){
			head=NULL;
		}
		void insert(char data){
			rlenode* newnode=new rlenode;
			newnode->data=data;
			newnode->next=NULL;
			if (head==NULL){
				head=newnode;
				return;
			}
			rlenode *temp=head;
			while (temp->next!=NULL){
				temp=temp->next;
			}
			temp->next=newnode;
		}
		void print(){
			rlenode* temp=head;
			while (temp!=NULL){
				cout<<temp->data;
				if (temp->next!=NULL){
					cout<<"->";
				}
				temp=temp->next;
			}
		}
};

//****************************MAIN*****************************************
int main(){
	int option;
	mainscreen();
	title();
	cout<<"\n\n\n\n\tDear User, Choose One Option: \n\t\t"
	<<"1. Compress Files.\n\t\t2. Compress the input string.\n\n\t"
	<<"Enter your choice number: ";
	cin>>option;
	if (option==1){
		dofilingwork();
	}
	else{
		system("cls");
		title();
		fflush(stdin);
		cout<<"\n\n\n\tEnter the String to compress: ";
		getline(cin,filedata);
		
		//HUFFMAN ENCODING
		//extract unique characters and count their frequency
		calculatecharsfreq();
		cout<<"\n\n";
		encodehuffmantree();
		cout<<"\n\nThe String Size Difference: \n\tOriginal String Size: ";
		float totalorfreq=0;
		float totalcobits=0;
		for (int j=0; j<noofchars; j++){
			totalorfreq=totalorfreq+characters[j].freq;
			totalcobits=totalcobits+characters[j].noofbits;
		}
		float compdiff=((totalorfreq*8)-totalcobits)/(totalorfreq*8);
		cout<<totalorfreq*8<<" bits or "<<totalorfreq<<" bytes.\n\tCompressed String Size: "<<totalcobits<<" bits or "<<totalcobits/8<<" bytes."
		<<"\n\nCompressed by "<<compdiff*100<<"%";
		getch();
		
		//RUN LENGTH ENCODING
		linkedlist compress;
		float orsize=0;
		for (int i=0; i<filedata.length(); i++){
			compress.insert(filedata[i]);
			orsize++; //counting no of bytes
		}
		cout<<"\n\n\n\n\n\t\tRUN LENGTH ENCODING=>\n\t\t";
		compress=run_length_encode(compress);
		compress.print();
		float compsize=0;
		rlenode *temp=compress.head;
		while (temp!=NULL){
			compsize++;
			temp=temp->next;
		}
		cout<<"\n\nThe String Size Difference: \n\tOriginal String Size: "<<orsize<<" bytes.\n\tCompressed String Size: "<<compsize<<" bytes.";
		float compdiff2=(orsize-compsize)/orsize;
		cout<<"\n\nCompressed by "<<compdiff2*100<<"%";
		
		//Comparing which one is good
		if (compdiff2*100>compdiff*100){
			cout<<"\n\n\nThe Run Length Encoding is found to be an efficient way to compress the input string.\n";
		}
		else if (compdiff2*100<compdiff*100){
			cout<<"\n\n\nThe Huffman Encoding is found to be an efficient way to compress the input string.\n";
		}
		else{
			cout<<"\n\n\nBoth are found to be an efficient ways to compress the input string.\n";
		}
		getch();
	}
	signoff();
}

//******************FUNCTION DEFINATIONS*********************************

//----------------------------SLEEP--------------------------------
void sleep(int size){
	int i;
	for (i=0; i<size; i++){
	}
}

//---------------------------MAINSCREEN----------------------------
void mainscreen(){
	string text;
	
	cout<<"\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\t\t\t\t\t\t\tEnter any key to start!";
	getch();
	system("CLS");
	system("COLOR F5");
	cout<<"\nWELCOME!\n"<<endl;
	
	ifstream myfile("mainscreends.txt");
	try{
		if (!myfile){
			throw -1;
		}
		getline(myfile,text);
		while (myfile){
			cout<<text<<endl;
			sleep(3000000);
			getline(myfile,text);
		}
		myfile.close();
		cout<<endl<<endl;
	}
	catch(int x){
		cout<<"Mainscreen file not found!";
	}
	system("pause");
	system("CLS");
}

//---------------------------TITLE---------------------------------
void title(){
	system("COLOR F0");
	cout<<"........................................................................................................................\n\n\t\t\t\t\t\t"<<
	"HUFFMAN VS RLE COMPRESSION\n\n"
	<<"........................................................................................................................"<<endl;
}

//--------------------Extract String From File---------------------
void extractstringfromfile(string filename){
	ifstream fin;
	fin.open(filename.c_str());
	if (!fin){
		cout<<filename<<" Not Found!"<<endl;
		return;
	}
	string temp;
	fin>>temp;
	while (fin){
		filedata=filedata+temp;
		fin>>temp;
	}
	fin.close();
}

//-------Calculate Each Unique Character and its frequency---------
void calculatecharsfreq(){
	bool visited[256]={false};
	for (int i=0; i<filedata.length(); i++){
		char ch=filedata[i];
		if (visited[ch]==false && ch!=' '){
			characters[noofchars].character=ch;
			characters[noofchars].freq=1;
			for (int j=i+1; j<filedata.length(); j++){
				if (characters[noofchars].character==filedata[j]){
					characters[noofchars].freq++;
				}
			}
			noofchars++;
			visited[ch]=true;
		}
	}
}

//----------------------ENCODE HUFFMAN TREE------------------------
void encodehuffmantree(){
	cout<<"\tHuffman Coding Operations=>\n"<<endl;
	node *roothufftree=buildhuffmantree();
	int arr[200]={0}; //max tree height assumed to be 200
	int top=0;
	printhuffmancodes(roothufftree,arr,top);
	//checking that each character got the correct code as shown
	cout<<"Character\t\tFrequency\t\tHuff-Code  (No Of Bits)\n";
	for (int i=0; i<noofchars; i++){
		cout<<characters[i].character<<"\t\t\t"<<characters[i].freq
		<<"\t\t\t"<<characters[i].code<<"  ("<<characters[i].noofbits<<")"<<endl;
	}
}

//----------------------LEAF CHECK------------------------------
bool leafcheck(node *n){
	if (n->left==NULL && n->right==NULL){
		return true;
	}
	return false;
}

//----------------------CREATE MIN HEAP------------------------
minheap* createminheap(){
	minheap* heap=new minheap(noofchars);
	for (int i=0; i<noofchars; i++){
		heap->chars[i]=new node(characters[i].character, characters[i].freq);
	}
	heap->count=noofchars;
	heap->buildminheap();
	return heap;
}

//------------------BUILD HUFFMAN BINARY TREE------------------
node* buildhuffmantree(){
	node *left, *right, *top;
	minheap* heap=createminheap();
	while (heap->issizeone()==false){
		//maintaining the property of tree
		left=heap->extractmin();
		right=heap->extractmin();
		top=new node('&', left->freq+right->freq);
		top->left=left;
		top->right=right;
		heap->insert(top);
	}
	//return the root of tree
	return heap->extractmin();
}

//--------SAVE HUFFMAN CODES WITH THEIR CHARACTERS-----------
void savehuffmancode(char charac, int arr[], int top){
	int index=-1;
	for (int i=0; i<noofchars; i++){
		if (characters[i].character==charac){
			index=i;
			break;
		}
	}
	if (index==-1){
		return;
	}
	ostringstream os;
	for (int i=0; i<top; i++){
		os<<arr[i];
	}
	string str(os.str());
	characters[index].code=str;
	characters[index].noofbits=top;
}

//---------------PRINT HUFF CODES RECURSIVELY---------------
void printhuffmancodes(node *root, int arr[], int top){
	if (root->left!=NULL){
		arr[top]=0;
		printhuffmancodes(root->left, arr, top+1);
	}
	if (root->right!=NULL){
		arr[top]=1;
		printhuffmancodes(root->right, arr, top+1);
	}
	if (leafcheck(root)){
		savehuffmancode(root->data,arr,top);
	}
}

//-------------FILING COMPRESSION AS FOLLOWS---------------
void dofilingwork(){
	string filenames[3]={"compress1_repeatonecharonly_text.txt","compress2_repeatedly_same_characters.txt","compress3_random_text.txt"};
	for (int i=0; i<3; i++){
		system("cls");
		title();
		cout<<"\n\n\nFile Name '"<<filenames[i]<<"' Compression as follows: "<<endl;
		
		//to start over again
		filedata="";
		noofchars=0; 
		extractstringfromfile(filenames[i]);
		//extract unique characters and count their frequency
		calculatecharsfreq();
		encodehuffmantree();
		cout<<"\n\nThe File Size Difference: \n\tOriginal File Size: ";
		float totalorfreq=0;
		float totalcobits=0;
		for (int j=0; j<noofchars; j++){
			totalorfreq=totalorfreq+characters[j].freq;
			totalcobits=totalcobits+characters[j].noofbits;
		}
		float compdiff=((totalorfreq*8)-totalcobits)/(totalorfreq*8);
		cout<<totalorfreq*8<<" bits or "<<totalorfreq<<" bytes.\n\tCompressed File Size: "<<totalcobits<<" bits or "<<totalcobits/8<<" bytes."
		<<"\n\nCompressed by "<<compdiff*100<<"%";
		getch();
	}
}

//-----------------RUN LENGTH ENCODING---------------------
linkedlist run_length_encode(linkedlist l1){
	rlenode* ptr=l1.head;
	linkedlist temp;
	temp.insert(ptr->data);
	char c=ptr->data;
	ptr=ptr->next;
	int count=1;
	while (ptr!=NULL){
		char x=ptr->data;
		if (c==x){
			count++;
		}
		else{
			if (count>1){
				if (count>9){
					temp.insert('0'+(count/10));
				}
				temp.insert('0'+(count%10));
			}
			count=1;
			temp.insert(x);
			c=x;
		}
		ptr=ptr->next;
	}
	if (count!=0){
		temp.insert('0'+count);
	}
	return temp;
}

//---------------------SIGN OFF----------------------------
void signoff(){
	system("cls");
	cout<<"\n\n\n\n\n\n\n\n\n\n\t\t\t\t\t\t\t\t"<<
	"***********************************************************************\n\t\t\t\t\t\t\t\t";
    sleep(30000000);
	cout<<"***********************************************************************\n\t\t\t\t\t\t\t\t";
	sleep(30000000);
	cout<<"**                                                                   **\n\t\t\t\t\t\t\t\t";
	sleep(3000000);
	cout<<"**                              THANK YOU                            **\n\t\t\t\t\t\t\t\t";
	sleep(3000000);
	cout<<"**                                                                   **\n\t\t\t\t\t\t\t\t";
	sleep(30000000);
	cout<<"***********************************************************************\n\t\t\t\t\t\t\t\t";
	sleep(30000000);
	cout<<"***********************************************************************\n\n\n"<<endl;
}


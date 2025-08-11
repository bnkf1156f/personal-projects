#include <stdio.h>
#include <math.h>
#include <string.h>
#include <conio.h> //use for getch(), system(commands)

int noofproducts = 13; //declared it so if any changes in noofproducts by each store then only changed once for the whole program to be implemented.
const int securecheck = 9452; /*add or delete can only be excecuted by office-workers only; therefore if any user asks to perform the add or delete asks, he/she
will be asked that security number allocated to workers only(assumed) and then they will perform the tasks accordingly of add or delete*/
	
struct collection{
	
	int itemid;
	char prodname[50]; //maximum size of the product name will not exceed 50.
	float price;
	char quality; //A(1st), B(2nd), C(3rd).
};

/*each store will only be allowed to showcase 30 products in this program; however only 13 will be pre-intialized and the others will be left empty, which will
be observed as the space for add or delete operations (during runtime) to be performed. Also the 13 pre-initialized products will be same (excluding price 
and quality)*/

struct collection store1[30];
struct collection store2[30];
char name[15];//maximum size allocated for the first name is 15 

/*each store popularity (assumed) given is calculated by the storepref quality and price counters, and these will be used to help 
our customers understand the review of each store and make shopping easier for our customers. Also at the end of comparison, the user will be asked that which
store they prefer to buy that product, and according that storepref counter is incremented during runtime*/

int store1prefquality = 15;
int store1prefprice = 10;
int store2prefquality = 18;
int store2prefprice = 9;

void mainscreen(void);
void titlem(void);
void title(void);
void displaydetails(void);
void initializestore1(void);
void initializestore2(void);
void survey();
void seecatalogue(void);
void reviewstores(void);
void compareproducts(void);
void deleteproducts(void);
void addproducts(void);

//MAIN FUNCTION
int main(void){
	 
	char choice, check[4];
	int snum;
	
	mainscreen();
	initializestore1();
	initializestore2();
	system("COLOR F1");
	
	while(1)
	{
		system("cls");
		titlem();
		getch();
		
		printf("\nWe will be pleased to help you so please stay connected!\n\nPlease provide your name(N/A if you don't want): ");
		gets(name);
		
		printf("\n\n\nHello %s! Before asking for any details, we want you to first understand how our program works.\nIf you are interested in learning the details, Press Yes/No: ", name);
		scanf(" %s", &check);
		
		if ((strcmp(check,"Yes")==0)||(strcmp(check,"YES")==0)||(strcmp(check,"yes")==0)||(strcmp(check,"y")==0)||(strcmp(check,"Y")==0))
		{
			displaydetails();
		}
		else
		{
			system("cls");
		}
		
		title();
		system("COLOR F1");
		
		W:
		
		printf("\nTASKS==>\nChoose between: \nS-See Catalogue\nC-Compare \nA-Add \nD-Delete \nR-Read Reviews\nPlease enter the task Ma'am/Sir %s you want to perform: ",name);
		scanf(" %c", &choice);
		
		switch(choice)
		{
			case 'S':
			case 's':
				seecatalogue();
				break;
				
			case 'C':
			case 'c':
				compareproducts();
				break;
				
			case 'A':
			case 'a':
				addproducts();
				break;
				
			case 'D':
			case 'd':
				deleteproducts();
				break;	
				
			case 'R':
			case'r':
				reviewstores();
				break;
				
			default:
				printf("Invalid Input! Try again!\n");
				printf("\n\nPress Any key to continue.....\n");
				getch();
				system("cls");
		}
		
		title();
		printf("\nWould you like to be part of our survey?\nIt will hardly take 2 mins\n[Yes/No]: ");
		scanf(" %s", &check);
		
		if ((strcmp(check,"Yes")==0)||(strcmp(check,"YES")==0)||(strcmp(check,"yes")==0)||(strcmp(check,"y")==0)||(strcmp(check,"Y")==0))
		{
			survey();
			title();
		}
		printf("\nWant to re-do or perform any task(Yes/No): ");
		scanf(" %s",&check);
		
		if ((strcmp(check,"NO")==0)||(strcmp(check,"no")==0)||(strcmp(check,"n")==0)||(strcmp(check,"N")==0))
		{
			printf("\n\n************************************THANK YOU FOR CHOOSING US!*************************************\n\n");
			break;
		}
		system("cls");
		title();
		system("COLOR F2");
		goto W;
	}
}

//DISPLAY DETAILS FUNCTION
void displaydetails(void){
	system("cls");
	title();
	system("COLOR F2");
	printf("Menu-driven program with the facilities:\n1. Comparison between two stores' products.\n2. Add or Delete products (for office-workers only).\n3.Review stores' popularity.\n4.See Catalogue of each store\n");
	printf("\nWe are also working to update features in this program to facilitate our customers.\nReexecute program if want to refresh all the settings to default\n");
	printf("If found any problem, contact:03---------\nFILES OF BOTH STORES ARE AVAILABLE TOO!\n");
	printf("\n**********************************************************************************************************");
	printf("\n\n\nPress Any key to continue.....\n");
	getch();
	system("cls");//use to clear the screen for further function.
}

//FILING STORE1 READ OPERATION
void initializestore1(void){
	
	int i=0;
	char buffer[300];
	FILE *fp=fopen("store1.txt","r");
	
	if (fp==NULL)
	{
		printf("ERROR! FILE DOESN'T EXIST!");
		return;
	}
	fgets(buffer, 300, fp);
	
	while (!feof(fp))
	{
		struct collection c;
		sscanf(buffer, "%d %s %f %c",&store1[i].itemid,&store1[i].prodname,&store1[i].price,&store1[i].quality);
		fgets(buffer, 300, fp);
		i++;
	}
	fclose(fp);
}

//FILING STORE2 READ OPERATION
void initializestore2(void){
	
	int i=0;
	char buffer[200];
	FILE *fp=fopen("store2.txt","r");
	
	if (fp==NULL)
	{
		printf("ERROR! FILE DOESN'T EXIST!");
		return;
	}
	fgets(buffer, 200, fp);
	
	while (!feof(fp))
	{
		sscanf(buffer, "%d %s %f %c",&store2[i].itemid,&store2[i].prodname,&store2[i].price,&store2[i].quality);
		fgets(buffer, 200, fp);
		i++;
	}
	fclose(fp);
}

//TITLE MAIN FUNCTION
void titlem(void){
	int y;
	printf("\n\n********************************************************************************************************\n\n");
	for (y=0; y<=8888888; y++){
	}
	printf("\t\t\t\t\tCOMPARE-N-DECIDE!\n\n");
	for (y=0; y<=8888888; y++){
	}
	printf("********************************************************************************************************\n\n");
}

//TITLE FUNCTION
void title(void){
	printf("\n\n********************************************************************************************************\n\n");
	printf("\t\t\t\t\tCOMPARE-N-DECIDE!\n\n");
	printf("********************************************************************************************************\n\n");
}

//MAIN SCREEN FUNCTION
void mainscreen(void){
	system("COLOR F0");
	
	getch();
	int y;
	char tempmem[100];
	FILE *fptr=fopen("mainscreen.txt","r");
	if (fptr==NULL){
		printf("ERROR!");
		return;
	}
	
	fgets(tempmem,100,fptr);
	while (!feof(fptr)){
		printf("%s\n",tempmem);
		for (y=0; y<8888888; y++){}
		fgets(tempmem,100,fptr);
	}
	
	printf("\n*_*_*_*_*_*_*_*_*_*_*_*_*_*_*_*_*_*_*_*_*_*_*_*_*_*_*_*_*_*_*_*_*_*_*_*_*_*_*_*_*_*_*_*_*_*_*_*_*_*_*_*_*_*_*_*_*_*_*_*");
	printf("\n\n\nPress Any key to continue.....\n");
	getch();
	system("cls");//use to clear the screen for further function.
	fclose(fptr);
}

//SURVEY FUNCTION
void survey(void){
	
	system("cls");
	title();
	system("COLOR F6");
	int option;
	E:
	printf("\n\nWhich store would you prefer to buy products if quality is concerned?\n1-Store 1\n2-Store 2\nAnswer here: ");
	scanf("%d", &option);
	
	if (option==1)
	{
		store1prefquality++;
	}
	else if (option==2)
	{
		store2prefquality++;
	}
	else
	{
		printf("Wrong answer. Try again!");
		goto E;
	}
	F:
	printf("\n\nWhich store would you prefer to buy products if reasonable price is concerned?\n1-Store 1\n2-Store 2\nAnswer here: ");
	scanf("%d", &option);
	
	if (option==1)
	{
		store1prefprice++;
	}
	else if (option==2)
	{
		store2prefprice++;
	}
	else
	{
		printf("Wrong answer. Try again!");
		goto F;
	}
	printf("\n\n^^^^^^^^^^^^^^^^^^^^^^^^^^THANK YOU FOR THE SURVEY!^^^^^^^^^^^^^^^^^^^^^^^^^^");
	printf("\n\n\n\n\nPress Any key to continue.....\n");
	getch();
	system("cls");
	
}

//SEE CATALOGUE FUNCTION
void seecatalogue(void){
	
	//PRINTING PRODUCTNAME  STORE1PRICE  STORE2PRICE
	
	system("cls");
	system("COLOR F5");
	int i;
	title();
	
	printf("\n%-25s%-25s%-25s\n","PRODUCT NAME","STORE 1 PRICE","STORE 2 PRICE");
	printf("********************************************************************************************************\n");
	
	for (i=0; i<noofproducts; i++)
	{
		printf("%-25s%-25.2f%-25.2f\n",store1[i].prodname,store1[i].price,store2[i].price);
	}
	printf("\n********************************************************************************************************");
	printf("\n\nWAITING FOR YOUR ORDER!\n");
	printf("\n\n\nPress Any key to continue.....\n");
	getch();
	system("cls");
	
}

//REVIEW STORES FUNCTION
void reviewstores(void){
	
	system("cls");
	title();
	system("COLOR F3");
	printf("\nREVIEW OF THE STORES AS PER THE DATA AVAILABLE STATES THAT:\n\n");
	
	if (store1prefquality>store2prefquality)
	{
		printf("As per the quality is concerned, STORE 1 has won the race!\n\n");
	}
	else if (store1prefquality<store2prefquality)
	{
		printf("As per the quality is concerned, STORE 2 has won the race!\n\n");
	}
	else
	{
		printf("Both STORES are doing great with the respect to quality!\n\n");
	}
	
	if (store1prefprice>store2prefprice)
	{
		printf("As per the reasonable price is concerned, STORE 1 has won the race!\n\n");
	}
	else if (store1prefprice<store2prefprice)
	{
		printf("As per the reasonable price is concerned, STORE 2 has won the race!\n\n");
	} 
	else
	{
		printf("Both STORES are doing great with the respect to reasonable price!\n\n");
	}
	
	printf("\n\n-----------------------------------------WE HOPE YOU FIND OUR REVIEWS USEFUL!-----------------------------------------\n\n\n");
	printf("\n\n\nPress Any key to continue.....\n");
	getch();
	system("cls");
}

//COMPARE PRODUCTS FUNCTION
void compareproducts(void){
	
	char pname[50], choice;
	int i, ret1, ret2, found;
	
	C:
	i=0; found=-1;
	system("cls");
	title();
	system("COLOR F4");
	printf("\nBefore moving forward, Do you want to see the catalogue? [y/n]:");
	scanf(" %c",&choice);
	
	if ((choice=='y')||(choice=='Y'))
	{
		seecatalogue();
		title();
		system("COLOR F4");
	}
	
	printf("\nEnter the name of the product you want to search(please make sure that you write the whole name of the product): ");
	getchar();
	gets(pname);
	
	while (1)
	{
		//makes sure that the same product is available in both stores
		ret1=strcmp(store1[i].prodname,pname);
		ret2=strcmp(store2[i].prodname,pname);
		
		if ((ret1==0)||(ret2==0))
		{
			found = i;
			printf("\nTHE PRODUCT FOUND SUCCESSFULLY IN BOTH STORES!\n\n"); 
			break;
		}
		if (i>noofproducts)
		{
			break;
		}
		i++;
	}
	
	if (found==-1)
	{
		printf("\nWE ARE SORRY BUT THE PRODUCT ISN'T AVAILABLE IN BOTH STORES\n");
		printf("Do you want to try again?[y/n]: ");
		scanf(" %c", &choice);
		
		if ((choice=='y')||(choice=='Y'))
		{
			goto C;
		}
	}
	else
	{
		D:
		printf("\nDear Ma'am/Sir %s, What is your priority?\nR-reasonable price, Q-quality\nAnswer here: ",name);
		scanf(" %c", &choice);
		
		if ((choice=='Q')||(choice=='q'))
		{
			printf("\n\nAS PER THE QUALITY IS CONCERNED: ");
			
			if (store1[found].quality>store2[found].quality)
			{
				printf("We recommend you to buy %s from Store 2!\nSTORE1 QUALITY: %c\nSTORE2 QUALITY: %c",pname,store1[found].quality,store2[found].quality);
			}
			else if (store1[found].quality<store2[found].quality)
			{
				printf("We recommend you to buy %s from Store 1!\nSTORE1 QUALITY: %c\nSTORE2 QUALITY: %c",pname,store1[found].quality,store2[found].quality);
			}
			else
			{
				printf("You can buy %s from any store you find easy to access!\nSTORE1 QUALITY: %c\nSTORE2 QUALITY: %c",pname,store1[found].quality,store2[found].quality);
			}
		}
		else if ((choice=='R')||(choice=='r'))
		{
			printf("\n\nAS PER THE REASONABLE PRICE IS CONCERNED: ");
			
			if (store1[found].price>store2[found].price)
			{
				printf("We recommend you to buy %s from Store 2!\nSTORE1 PRICE: %.2f\nSTORE2 PRICE: %.2f",pname,store1[found].price,store2[found].price);
			}
			else if (store1[found].price<store2[found].price)
			{
				printf("We recommend you to buy %s from Store 1!\nSTORE1 PRICE: %.2f\nSTORE2 PRICE: %.2f",pname,store1[found].price,store2[found].price);
			}
			else
			{
				printf("You can buy %s from any store you find easy to access!\nSTORE1 PRICE: %.2f\nSTORE2 PRICE: %.2f",pname,store1[found].price,store2[found].price);
			}
		}
		else
		{
			printf("INVALID INPUT!\nDo you want to try again?[y/n]: ");
			scanf(" %c", &choice);
			
			if ((choice=='y')||(choice=='Y'))
			{
				goto D;
			}
		}
	}
	printf("\n\nDo you want to use the compare for any other product?\n[y/n]:");
	scanf(" %c", &choice);
	
	if ((choice=='y')||(choice=='Y'))
	{
		goto C;
	}
	printf("\n\n\nPress Any key to continue.....\n");
	getch();
	system("cls");
}

//DELETE PRODUCTS FUNCTION
void deleteproducts(void){
	
	int snum, ret1, ret2,i;
	char choice, delname[30], found;
	
	A:	
		
	system("cls");
	title();
	system("COLOR F5");
	
	printf("\nEnter the security number:");
	scanf("%d", &snum);
	
	if (snum==securecheck)
	{
		B:
		found=0;i=0;
		printf("\nEnter the name of the product you want to delete (please make sure that you write the whole name of the product): ");
		getchar();
		gets(delname);
		
		
		while (1)
		{
			//makes sure that the same product is available in both stores
			ret1=strcmp(store1[i].prodname,delname);
			ret2=strcmp(store2[i].prodname,delname);
			
			if ((ret1==0)||(ret2==0))
			{
				found=1;
				break;
			}
			if (i>noofproducts)
			{
				break;
			}
			i++;	
		}
		
		if (found==0)
		{
			printf("\nWE ARE SORRY BUT THE PRODUCT ISN'T AVAILABLE IN BOTH STORES\n");
			printf("Do you want to try again?[y/n]: ");
			scanf(" %c", &choice);
			
			if ((choice=='y')||(choice=='Y'))
			{
				goto B;
			}
		}
		
		else
		{
			
			if (i!=noofproducts-1){
				while(1)
				{
					store1[i].itemid=store1[i+1].itemid;
					store1[i].price=store1[i+1].price;
					strcpy(store1[i].prodname,store1[i+1].prodname);
					store1[i].quality=store1[i+1].quality;
					
					store2[i].itemid=store2[i+1].itemid;
					store2[i].price=store2[i+1].price;
					strcpy(store2[i].prodname,store2[i+1].prodname);
					store1[i].quality=store1[i+1].quality;
					
					if (i==noofproducts-1)
					{
						break;
					}
					i++;
				}
			}
			noofproducts--;
			printf("\n\nThe product %s has successfully been removed. ",delname);
		}
	}
	
	else
	{
		printf("Invalid security number!\nNOT ALLOWED TO PERFORM THIS ACTION. Do you want to Try again[y/n]: ");
		scanf(" %c",&choice);
		
		if ((choice=='Y')||(choice=='y'))
			goto A;
	}	
	printf("\n\n\nPress Any key to continue.....\n");
	getch();
	system("cls");
}

//ADD PRODUCTS FUNCTION
void addproducts(void){
	
	int snum, wronga,wrongd;
	float p1, p2;
	char choice, pname[40], q1, q2;
	
	B:
	system("cls");
	title();
	system("COLOR F5");
	
	printf("\nEnter the security number:");
	scanf("%d", &snum);
	
	if (snum==securecheck)
	{
		G:
		printf("Enter the name of the product you want to add in both stores: ");
		scanf(" %s", &pname);
		
		printf("Enter the price of product in store 1: ");
		scanf("%f",&p1);
		printf("Enter the price of product in store 2: ");
		scanf("%f",&p2);
		
		printf("Enter the quality of store 1: ");
		scanf(" %c",&q1);
		printf("Enter the quality of store 2: ");
		scanf(" %c",&q2);
		
		int checkq, checkp=1, temp;
		checkq=(q1>='A')&&(q1<='C')&&(q2>='A')&&(q2<='C');
		int dup1=p1;
		int dup2=p2;
		while (dup1!=0){
			temp=dup1%10;
			dup1=dup1/10;
			if ((temp<0)||(temp>9)){
				checkp=0;
			}
		}
		while (dup2!=0){
			temp=dup2%10;
			dup2=dup2/10;
			if ((temp<0)||(temp>9)){
				checkp=0;
			}
		}
		
		if ((checkq==1)&&(checkp==1))
		{
			store1[noofproducts].itemid=store1[noofproducts-1].itemid + 1;
			store2[noofproducts].itemid=store2[noofproducts-1].itemid + 1;
			store1[noofproducts].price=p1;
			store2[noofproducts].price=p2;
			strcpy(store1[noofproducts].prodname,pname);
			strcpy(store2[noofproducts].prodname,pname);
			store1[noofproducts].quality=q1;
			store2[noofproducts].quality=q2;
			printf("PRODUCTS ADDED SUCCESSFULLY!");
			noofproducts++;
		}
		else
		{
			printf("\n\nINCORRECT VALUES INPUT! PLEASE TRY AGAIN.\n");
			printf("Do you want to try again (y/n): ");
			scanf(" %c", &choice);
			
			if ((choice=='y')||(choice=='Y'))
			{
				goto G;
			}
		}
		
	}
	
	else
	{
		printf("Invalid security number!\nNOT ALLOWED TO PERFORM THIS ACTION. Do you want to Try again[y/n]: ");
		scanf(" %c",&choice);
		
		if ((choice=='Y')||(choice=='y'))
			goto B;
	}
	
	printf("\n\n\nPress Any key to continue.....\n");
	getch();
	system("cls");
	
}                                      




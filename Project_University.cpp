#include<iostream>
#include<iomanip>
#include<fstream>
#include<string.h>
using namespace std;

class University{
	protected:
		int id;
		char name[20];
		char gender[20];
	public:
		University(){
			id=0;
			strcpy(name,"N/A");
			strcpy(gender,"N/A");
		}
		void Input(){
			cout<<"Enter Id         : "; cin>>id;
			cout<<"Enter Name       : "; fflush(stdin); cin.getline(name,20);
			cout<<"Enter Gender     : "; cin.getline(gender,20);
		}
		void Output(){
			cout<<left<<setw(10)<<id
					  <<setw(20)<<name
					  <<setw(20)<<gender;
		}
};

class Student:public University{
	private:
		int att;
		int hw;
		int quize;
		int ass;
		int midterm;
		int final;
	public:
		Student():University(){
			att=hw=quize=ass=midterm=final=0.0;
		}
		void Input(){
			University::Input();
			cout<<"Enter Attenden   : "; cin>>att;
			cout<<"Enter Homework   : "; cin>>hw;
			cout<<"Enter Quize      : "; cin>>quize;
			cout<<"Enter Assignment : "; cin>>ass;
			cout<<"Enter Midterm    : "; cin>>midterm;
			cout<<"Enter Final      : "; cin>>final;
		}
		float total(){
			return att+hw+quize+ass+midterm+final;
		}
		char grade(){
			char grade;
			if(total()<50){
			grade='F';
			}else if(total()<=60){
				grade='E';
			}else if(total()<=70){
				grade='D';
			}else if(total()<=80){
				grade='C';
			}else if(total()<=90){
				grade='B';
			}else {
				grade='A';
			}
			return grade;
		}
		void Output(){
			University::Output();
			cout<<left<<setw(15)<<att
				      <<setw(15)<<hw
				      <<setw(15)<<quize
				      <<setw(15)<<ass
				      <<fixed<<setprecision(2)
				      <<setw(15)<<midterm
				      <<setw(15)<<final
				      <<setw(15)<<total()
				      <<setw(15)<<grade()
				      <<endl;
			 cout<<string(160,'-')<<endl;
		}
		void Header(){
			cout<<string(160,'=')<<endl;
			cout<<left<<setw(10)<<"ID"
					  <<setw(20)<<"NAME"
					  <<setw(20)<<"GENDER"
					  <<setw(15)<<"ATTENDEN"
					  <<setw(15)<<"HOMEWORK"
					  <<setw(15)<<"QUIZE"
					  <<setw(15)<<"ASSIGNMENT"
					  <<setw(15)<<"MIDTERM"
					  <<setw(15)<<"FINAL"
					  <<setw(15)<<"TOTAL"
					  <<setw(15)<<"GRADE"
					  <<endl;
		    cout<<string(160,'-')<<endl;
		}
		char *getName(){
			return name;
		}
		int getId(){
			return id;
		}
};

int main(){
	
	fstream file;
	Student stu;
	int i,n,j;
	int option;
	
	do{
		cout<<"=========> List Of Student <========="<<endl;
		cout<<"[1]. Write  Information Of Student..."<<endl;
		cout<<"[2]. Read   Information Of Student..."<<endl;
		cout<<"[3]. Search Information Of Student..."<<endl;
		cout<<"[4]. Update Information Of Student..."<<endl;
		cout<<"[5]. Remove Information Of Student..."<<endl;
		cout<<"[6]. Insert Information Of Student..."<<endl;
		cout<<"[7]. Append Information Of Student..."<<endl;
		cout<<"[8]. Short  Information Of Student..."<<endl;
		cout<<"[9]. Or [0] For Exit................."<<endl;
		cout<<"-------------------------------------"<<endl;
		cout<<"Chhose one option => ";
		cin>>option;
		switch(option){
			case 1:{
				system("color 1");
				file.open("Students.bin",ios::out|ios::binary);
				if(!file){
					cout<<"Error file\n";
					return 0;
				}
				cout<<"How many student do you want to input : ";
				cin>>n;
				
				for(i=0; i<n; i++){
					cout<<"\n=========> Students "<<(i+1)<<endl;
					stu.Input();
					file.write((char*)&stu,sizeof(stu));
				}
				file.close();
				break;
			}
			case 2:{
				system("color b");
				file.open("Students.bin",ios::in|ios::binary);
				if(!file){
					cout<<"Error file\n";
					return 0;
				}
				stu.Header();
				while(file.read((char*)&stu,sizeof(stu))){
					stu.Output();
				}
				file.close();
				break;
			}
			case 3:{
				system("color b");
				char search[20];
				bool find=false;
				file.open("Students.bin",ios::in|ios::binary);
				if(!file){
					cout<<"Error file\n";
					return 0;
				}
				cout<<"Enetr student name to search : ";
				fflush(stdin); cin.getline(search,20);
				stu.Header();
				while(file.read((char*)&stu,sizeof(stu))){
					if(stricmp(search,stu.getName())==0){
						stu.Output();
						find=true;
					}
				}
				if(find){
					cout<<"Search han found.!\n";
				}else{
					cout<<"Search not found.!\n";
				}
				file.close();
				break;
			}
			case 4:{
				system("color b");
				char update[20];
				fstream file_stor;
				file.open("Students.bin",ios::in|ios::binary);
				file_stor.open("Stor.bin",ios::out|ios::binary);
				if(!file){
					cout<<"Error file\n";
					return 0;
				}
				cout<<"Enter student name to update : ";
				fflush(stdin); cin.getline(update,20);
				while(file.read((char*)&stu,sizeof(stu))){
					if(stricmp(update,stu.getName())==0){
						stu.Input();
						file_stor.write((char*)&stu,sizeof(stu));
					}else{
						file_stor.write((char*)&stu,sizeof(stu));	
					}
				}
				file.close();
				file_stor.close();
				remove("Students.bin");
				rename("Stor.bin","Students.bin");
				break;
			}
			case 5:{
				system("color b");
				int del;
				bool find=false;
				fstream file_stor;
				file.open("Students.bin",ios::in|ios::binary);
				file_stor.open("Stor.bin",ios::out|ios::binary);
				if(!file){
					cout<<"Error file\n";
					return 0;
				}
				cout<<"Enter id to delete : ";
				cin>>del;
				while(file.read((char*)&stu,sizeof(stu))){
					if(del==stu.getId()){
						find=true;
					}else{
						file_stor.write((char*)&stu,sizeof(stu));
					}
				}
				if(find){
					cout<<"Delete Success.!\n";
				}else{
					cout<<"Delete False.!\n";
				}
				file.close();
				file_stor.close();
				remove("Students.bin");
				rename("Stor.bin","Students.bin");
				break;
			}
			case 6:{
				system("color b");
				int insert;
				fstream file_stor;
				Student stu1;
				file.open("Students.bin",ios::in|ios::binary);
				file_stor.open("Stor.bin",ios::out|ios::binary);
				if(!file){
					cout<<"Error file\n";
					return 0;
				}
				cout<<"Enter place student that you want to insert : ";
				cin>>insert;
				while(file.read((char*)&stu,sizeof(stu))){
					if(insert==stu.getId()){
						stu1.Input();
						file_stor.write((char*)&stu1,sizeof(stu1));
						file_stor.write((char*)&stu,sizeof(stu));
					}else{
						file_stor.write((char*)&stu,sizeof(stu));
					}
				}
				file.close();
				file_stor.close();
				remove("Students.bin");
				rename("Stor.bin","Students.bin");
				break;
			}
			case 7:{
				int add;
				system("color b");
				file.open("Students.bin",ios::app|ios::binary);
				if(!file){
					cout<<"Error file\n";
					return 0;
				}
				cout<<"How many student do you want to add more : ";
				cin>>add;
				
				for(i=0; i<add; i++){
					cout<<"\n=========> Students "<<(i+1)<<endl;
					stu.Input();
					file.write((char*)&stu,sizeof(stu));
				}
				file.close();
				break;
			}
			case 8:{
				system("color b");
				Student copy_stu[30],temp;
				int index=0;
				file.open("Students.bin",ios::in|ios::binary);
				if(!file){
					cout<<"Error file\n";
					return 0;
				}
				while(file.read((char*)&stu,sizeof(stu))){
					copy_stu[index]=stu;
					index++;
				}
				file.close();
				file.open("Students.bin",ios::out|ios::binary);
				if(!file){
					cout<<"Error file\n";
					return 0;
				}
				for(i=0; i<index; i++){
					for(j=i+1; j<index; j++){
						if(copy_stu[i].getId()>copy_stu[j].getId()){
							temp=copy_stu[i];
							copy_stu[i]=copy_stu[j];
							copy_stu[j]=temp;
						}
					}
				}
				for(i=0; i<index; i++){
					stu=copy_stu[i];
					file.write((char*)&stu,sizeof(stu));
				}
				file.close();
				file.open("Students.bin",ios::in|ios::binary);
				if(!file){
					cout<<"Error file\n";
					return 0;
				}
				stu.Header();
				while(file.read((char*)&stu,sizeof(stu))){
					stu.Output();
				}
				file.close();
				break;
			}
			case 9:case 0:{
				system("color c");
				cout<<"\n==========> Good Byeee.!!!\n";
				return 0;
				break;
			}
			default:{
				system("color c");
				cout<<"Please Look at List Of Student again.!!!\n";
				break;
			}
		}
		
	}while(1);
	
	return 0;
}

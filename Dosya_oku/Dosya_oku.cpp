#include "stdafx.h"
#include "stdio.h"
#include <fstream> // dosya i�lemleri
#include <iostream> // giri� ��k��
#include <string>	// string i�lemleri
#include <sstream> // stringi inte ve inti stringe �evirme i�lemleri..

using namespace std;

void ListeyeEkle(string str);
void dosyadanOku(string data_file,int kacinciKayit,int kayitAlani);
int kayitAlaniHesapla();
char *StrToHexStr(char *str);

string form[20][5]; // okunan kay�tlar� tutacak matris yap�s�..
int LEIndex=0; // form matrisinde kal�nan yeri tutar..

void main(int argc, char* argv[])
{
	string kacinciKayitBuff = argv[3];
	int kacinciKayit;
	istringstream buff(kacinciKayitBuff);
	buff>>kacinciKayit;
	int kayitAlani; // bir kay�t i�in gereken alan� tutacak..
	string str; // format_file dosyas�ndan sat�rlar� okuyacak..
	string format_file = argv[1],data_file=argv[2];
	ifstream gDosya(format_file.c_str()); // Format dosyas� a��l�yor..
	while(gDosya>>str)//S�rayla sat�rlar okunuyor..
	{
		ListeyeEkle(str);//form matrisine d�zenli olarak ekleniyor..
	}
	kayitAlani = kayitAlaniHesapla();
	cout<<endl<<endl;
	dosyadanOku(data_file,kacinciKayit,kayitAlani);
	cout<<endl;
	
}

void ListeyeEkle(string str) //okunan kay�tlar� form matrisine yazar..
{ 
	try
	{
		form[LEIndex][0].assign(str,0,str.find(',')); //str = Gamer,String,10,4-6,"******"
		str = str.substr(str.find(',')+1);//str = String,10,4-6,"******"
		form[LEIndex][1].assign(str,0,str.find(','));
		str = str.substr(str.find(',')+1);//str = 10,4-6,"******"
		form[LEIndex][2].assign(str,0,str.find(','));
		str = str.substr(str.find(',')+1);//str = 4-6,"******"
		
		if(str.find('-')!= -1) // '-' karakteri varsa random range alan�na yaz�lacak.. (�rnek i�in var)
		{
			form[LEIndex][3].assign(str,0,str.find(','));
			str = str.substr(str.find(',')+1);// str = "******"
		}
		else // '-' karakteri yoksa random range alan�na y-o-k yaz�lacak..
		{
			form[LEIndex][3]="y-o-k";
		}

		if(str.find('"') != -1) // '"' karakteri varsa format spec. alan�na yaz�lacak.. (�rnek i�in var)
		{
			form[LEIndex][4].assign(str);
		}
		else // '"' karakteri yoksa format spec alan�na y-o-k yaz�lacak..
		{
			form[LEIndex][4] = "y-o-k";
		}

		//matriste bir alt sat�ra ge�elim..
		LEIndex++;
	}
	catch(string hata)
	{
		cout<<"Format dosyasi hafizaya alinamadi..!"<<endl<<hata<<endl;
	}
}

void dosyadanOku(string data_file,int kacinciKayit,int kayitAlani)
{	
	int i=0; // field say�c�
	FILE *d = fopen(data_file.c_str(),"r"); // data_file okumaya a��l�yor
	int atlama=0;//ka�ar byte atlanaca��n� tutar
	for(i=0;i<LEIndex;i++) // herbir field i�in
	{			
		string type;  // tip bilgisini tutar
		string randStr = ""; // random �retti�imiz stringleri tutar..
		int randInt; // random �retti�imiz integerlar� tutar..
		int size; // boyut de�erlerini tutar..

		type = form[i][1]; // tip bilgisi string olarak al�n�yor
		istringstream buffer(form[i][2]); // boyut bilgisi string olarak al�n�yor ve integer'a �evirmek i�in buffer de�i�kenine al�n�yor
		buffer>>size; // boyut bilgisi tamsay� tipine �evriliyor
		char cBuff;
		char bosluk;

		if(type == "String") // string tipindeyse..
		{
			int i_2; // stringin s�rayla karakterlerini sayar..
			fseek(d,(kacinciKayit*kayitAlani) + atlama,SEEK_SET);
			cout<<"( ";
			for(i_2=0;i_2<size;i_2++) // stringi byte byte al..
			{
				fread(&cBuff,sizeof(char),1,d);
				
				printf("%x",cBuff);
				
				randStr+=cBuff;

			}
			cout<<" )    ";
			cout<<" "<<randStr<<endl;
		}
		else if(type == "Integer") // integer tipinde ise
		{
			int i_2;
		
			fseek(d,(kacinciKayit*kayitAlani) + atlama,SEEK_SET);
			
			for(i_2=0;i_2<(size-sizeof(int));i_2++) // integer i�in fazladan alan istenmi�se fazla olanlar bo�luk ile dolduruluyor..
			{
				fread(&bosluk,sizeof(char),1,d);
			}
			fread(&randInt,sizeof(int),1,d); // tamsay� yaz�l�yor..
			cout<<"( ";
			printf("%x",randInt); // hex
			cout<<" )    ";
			cout<<randInt<<endl;
		}
		atlama+=size;
	}//for sonu--
	
	fclose(d);	
}

int kayitAlaniHesapla()
{
	int satirSayisi = LEIndex-1;
	int sayac = 0;
	int kayitAlani=0;
	
	while(sayac<=satirSayisi)
	{
		istringstream buffer(form[sayac][2]);//
		int ara;                            // str2int i�lemi...
		buffer>>ara;                       //
		kayitAlani += ara;
		sayac++;
	}
	return kayitAlani;
}


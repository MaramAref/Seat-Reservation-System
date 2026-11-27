#pragma once

#include<iostream>
#include<vector>
#include<cctype>
#include <string> 
#include <iomanip>
#include <fstream>
using namespace std;


struct stReservation{
	string ID;
	string Name;
	int Row;
	int Seat;
	bool MarkForCancle = false; 
};

namespace library
{
	void DisplayMenu()
	{
		        system("cls");
			    cout << "===========================================\n";
			    cout << "\t\tSEAT RESERVATION SYSTEM\n";
			    cout << "===========================================\n";
			    cout << "\t[1] Display Seating Chart.\n";
			    cout << "\t[2] Display Seats Info .\n";
				cout << "\t[3] Reserve a Seat.\n";
				cout << "\t[4] Cancel Reservation.\n";
				cout << "\t[5] Find Reservation.\n";
				cout << "\t[6] View Reservation Statistics.\n";
				cout << "\t[7] Exit.\n";
				cout << "===========================================\n";
	}
		
	void DisplayCancelMenu()
	{
				cout << "===========================================\n";
				cout << "\t\t CANCEL RESERVATION\n";
				cout << "===========================================\n";
				cout << "\t[1] Cancel Specific Reservation.\n";
				cout << "\t[2] Cancel All Reservation .\n";
				cout << "\t[3] Back to Main Menu.\n";
						
	}
	
	void ReturnToMenu()
	{
						
				cout<<"\n\nPress enter to return to main menu ...\n";
				system("pause>nul");
					
	}
	
	void GoBackToCancelMenue()
	{
			    cout << "\n\nPress any key to go back to Cancel Menue...";
			    system("pause>0");
			
	}
	
	void PrintHeader(string Header)
	{
			    cout << "\n----------------------------------------------------------------------\n";
			     cout << "\n\t\t" <<Header<<"\n\n" ;
				cout << "\n----------------------------------------------------------------------\n";
	}
	
	void print_div()
	{
						
				cout << "\n---------------------------------------------------------"; 
				cout << "-------------------------------------------\n" << endl;
				       
	}
	
	char** CreateMatrix(int Row,int Column)
	{
			char **SeatMatrix=new char *[Row];
				
				for(int i=0;i<Row;i++)
				{
						SeatMatrix[i]=new char [Column];
				}
				return SeatMatrix;
	}
	
	void FillMatrix(char **SeatMatrix,int Row,int Column,char value='O')
	{
			 	for(int i=0;i<Row;i++)
				{
			 		
				for(int j=0;j<Column;j++)
				{	 	
				   SeatMatrix[i][j]=value;
				   
				}
			     	
			}
			 	
	}
	
	void DeleteMatrix(char **&SeatMatrix,int Row)
	{
			if(SeatMatrix==nullptr)
			return;
			
			for(int i=0;i<Row;i++)
			{
			   delete [] SeatMatrix[i];
			}
			
			delete [] SeatMatrix;
			
			SeatMatrix=nullptr;
			
	}
	
	int ReadPositiveNumber(string Message)
	{
				int Number;
					 		
				do{
					
					cout<<Message<<endl;
					cin>>Number;
					
				}while(Number<=0);
					 		
					return Number;	
	}
	
	char ReadChar(string Message)
	{
				char Ch;
				 	
				cout<<Message<<endl;
				cin>>Ch;
					
				return Ch;
	}
	
	short ReadMenuOption(short limit)
	{
				short number=0;
				
				do{
					
					cout<<"Choose an option: ...\n";
					cin>>number;
					
				}while(number>limit || number<=0);
				
				return number;
	}
	
	string ReadReservationID()
	{
					string ID;
					cout<<"Please enter ID : \n";
					cin>>ID;
					return ID;
	}
	
		
	stReservation ReadReservationtData(string ID)
	{
				stReservation Reservation; 
				
				Reservation.ID = ID; 
				
				cout << "Enter Name ? "; 
			     getline(cin >> ws, Reservation.Name);
				
				cout << "Enter Row ? "; 
			      cin>> Reservation.Row; 
				
				cout << "Enter Seat ? "; 
			      cin>>Reservation.Seat;
				
				 
				 return Reservation; 
				 
	}
	
	 bool StorageSize(int Row,int Column,string FileName)
	{
		 	fstream File; 
		 	File.open(FileName, ios::out);
		 	
		if (File.is_open())
		{ 
		 	
			    File <<Row<<endl; 
			    File <<Column<<endl; 
			    
			    File.close();
			    return true;
		}
		else
		{
				cout<<"\n Error :could not save hall dimensions.\n";
				return false;
		}
		 	
   }
   
   bool LoadSize(int &Row,int &Column,string FileName)
   {
   	 	ifstream File(FileName); 
   	 	
   	 	if(!File.is_open())
   	 	return false;
   	 	
   	 	if(!(File>>Row>>Column))
		{
    		File.close();
    		return false;	
   	 	}
   	 	
   	 	File.close();
   	 	
   	 	if(Row<=0||Column<=0)
   	 	return false;
   	 	
   	   return true;
   	}
   	
    vector<string> SplitString(string S1, string Delim)
    {
    vector<string> vString;
    size_t pos = 0;
    string sWord;

    while ((pos = S1.find(Delim)) != string::npos)
    {
        sWord = S1.substr(0, pos);

        vString.push_back(sWord);

        S1.erase(0, pos + Delim.length());
    }

    vString.push_back(S1);

    return vString;
    }
	
	string ConvertRecordToLine(const stReservation &Reservation, string Delim="#//#")
	{
							string stReservationRecord="";
							stReservationRecord+=Reservation.ID+Delim;
							stReservationRecord+=Reservation.Name+Delim;
							stReservationRecord+=to_string(Reservation.Row)+Delim;
							stReservationRecord+=to_string(Reservation.Seat);
							
							
							return stReservationRecord;
							
	}
	
    bool ConvertLineToRecord(string Line,stReservation& Reservation,string Delim = "#//#")
    {    
    vector<string> vData = SplitString(Line, Delim);

    if (vData.size() != 4)
        return false;

    if (vData[0].empty() || vData[1].empty())
        return false;

    try
    {
        Reservation.ID = vData[0];
        Reservation.Name = vData[1];

        size_t Pos1, Pos2;

        Reservation.Row = stoi(vData[2], &Pos1);
        Reservation.Seat = stoi(vData[3], &Pos2);

        if (Pos1 != vData[2].length() ||
            Pos2 != vData[3].length())
            return false;

        if (Reservation.Row <= 0 || Reservation.Seat <= 0)
            return false;

        Reservation.MarkForCancle = false;

        return true;
    }
    catch (...)
    {
        return false;
    }
}
	
	vector<stReservation> LoadReservationsDataFromFile(string filename)
    {
    vector<stReservation> vReservations;

    ifstream MyFile(filename);

    if (!MyFile.is_open())
        return vReservations;

    string Line;
    stReservation Reservation;

    while (getline(MyFile, Line))
    {
        if (ConvertLineToRecord(Line, Reservation))
        {
            vReservations.push_back(Reservation);
        }
    }

    MyFile.close();

    return vReservations;
}
	
	
	bool IsSeatNotReservation(char **SeatMatrix,int Row,int Column)
	{
	    	
			return(SeatMatrix[Row-1][Column-1]=='O');
			
	}
	
	bool IsReservationExist(string ID,string filename)
	{
			 vector<stReservation>vReservation=LoadReservationsDataFromFile(filename);
						 for (const stReservation &R : vReservation){ 
						 
						if (R.ID ==ID )
						   return true; 
						   
						} 
						
					return false; 
	}
   	
   	bool IsValidSeat(int Row,int Seat,int TotalRow,int TotalSeats)
    {
	   	   	 	
	   	   	return (Row>=1 && Row<=TotalRow &&Seat>=1 &&Seat<=TotalSeats);
	   	   		 	
	}
	
	void PrintReservationRecordLine(const stReservation &Reservation)
	{
			cout << "| " << setw(15) << left << Reservation.ID;
			cout << "| " << setw(40) << left << Reservation.Name;
			cout << "| " << setw(10) << left << Reservation.Row;
			cout << "| " << setw(12) << left << Reservation.Seat;
			    
	}
	
	void DisplayReservationCard(const stReservation &Reservation)
	{
			    cout << "\nThe following are the Reservation details:\n";
			    cout << "-----------------------------------";
			    cout << "\nID           : " << Reservation.ID;
			    cout << "\nName         : " << Reservation.Name;
			    cout << "\nRow          : " << Reservation.Row;
			    cout << "\nSeat         : " << Reservation.Seat;
			    cout << "\n-----------------------------------\n";
	}
	
	void DisplaySeatingChart(char **SeatMatrix,int Row,int Column)
	{
		       cout << "=================================================================================================================================\n";
		  	    cout << "\n\t\tSEATING CHART\n\n" ;
		  	    cout << "=================================================================================================================================\n";
		  	    cout<<setw(10)<<" ";
		  	    
		  	    for(int i=0;i<Column;i++){
				  	cout<<setw(6)<<i+1;
				  }
		  	    cout<<"\n\n";
		  	    
		          for(int i=0;i<Row;i++)
		  	    {
		  			cout<<"Row"<<i+1<<setw(5)<<" ";
		  			
		  			for(int j=0;j<Column;j++)
		  			{	 	
		  				   
		  				cout<<setw(6)<<SeatMatrix[i][j];
		  			}
		  				cout<<endl;
		  				
		           }
		    cout << "\n\n\n=================================================================================================================================\n";
		    
		           cout<<"\n\nO = Available\n";
		           cout<<"X = Reserved\n";
		  	
	}
	
	
	void DisplaySeatsInfo(string FileName)
	{
		 	vector<stReservation>vReservation;
		 	vReservation=LoadReservationsDataFromFile(FileName);
		 	 cout << "\n\t\t\t\t Reservation List \n\n" ;
		 	 
		 	 
		 	  print_div();
		 	  
		 	  
		 	  
		 	  cout << "| " << left << setw(15) << "ID";
			  cout << "| " << left << setw(40) << "Name";
			  cout << "| " << left << setw(10) << "Row";
			  cout << "| " << left << setw(12) << "Seat";
			  
			   print_div();
			   
			   if (vReservation.size() == 0)
			    cout << "\t\t\t\tNo Reservations Available In the System!";
			    
			    else
				{
			    	for (stReservation Client : vReservation)
					        {
					
					            PrintReservationRecordLine(Client);
					            cout << endl;
					        }
					
					    print_div();
					
				}
				
	}
	
	
	void ReservationSeat(char **SeatMatrix,int Row,int Column)
	{
			  	
			  	SeatMatrix[Row-1][Column-1]='X';
			  	
	}
   	
   	void CancelReservationSeat(char **SeatMatrix,int Row,int Column)
	{
	   				  	
	   				  	SeatMatrix[Row-1][Column-1]='O';
	}
	
	bool SaveClientsDataToFile(string FileName, const vector <stReservation>& vReservations)
	{ 
				
				 fstream MyFile; 
				 MyFile.open(FileName, ios::out); 
				 
				 string DataLine; 
				  if (MyFile.is_open())
				  { 
				 
				  for (const stReservation &R : vReservations)
				  { 
				  
				   if (R.MarkForCancle == false)
				    { 
				   
				    DataLine = ConvertRecordToLine(R); 
				    MyFile << DataLine << endl; 
				    
				    } 
				 } 
				    
				  MyFile.close(); 
				  return !MyFile.fail();
				} 
				return false;
		}  
		
	bool FindReservationByID(string ID,const vector <stReservation>& vReservations, stReservation& Reservation) 
	{ 
					 for (const stReservation &R: vReservations){ 
					 
					  if (R.ID == ID) 
					    { 
					   Reservation = R; 
					   return true; 
					    } 
				        } 
					 return false; 
	} 
	
	void FindReservation(string filename)
	{
			stReservation Reservation; 
			vector<stReservation>vReservations=LoadReservationsDataFromFile(filename);
			string ID = ReadReservationID(); 
					    
			if (FindReservationByID(ID,vReservations,Reservation)){ 
				 DisplayReservationCard(Reservation); 
			} 
					       
			else 
			{ 
			cout << "\n Reservation with ID (" << ID << ") is NOT Found! \n"; 
			} 
			
	}
	
	bool AddDataLineToFile(string  FileName, string strDataLine)
	{
					fstream  MyFile;
					MyFile.open(FileName, ios::out | ios::app);
					
					if(MyFile.is_open()){
						MyFile<<strDataLine<<endl;
						MyFile.close();
						return true;
					}
					
					else{
					   cout<<"\n Error : could not open reservations file.\n";	
					   return false;
					}
					
	}
	
	bool AddNewReservation(char** SeatMatrix,string filename,int TotalRow,int TotalColumn,vector<stReservation>& vReservations)
	
	{
	    stReservation Reservation;
	
	    string ID = ReadReservationID();
	
	    while (IsReservationExist(ID, filename))
	    {
	        cout << "Reservation ID already exists. Enter another ID:\n";
	        ID = ReadReservationID();
	    }
	
	    Reservation = ReadReservationtData(ID);
	
	    if (!IsValidSeat(Reservation.Row, Reservation.Seat,TotalRow, TotalColumn))
	    {
	        cout << "\nSeat Out Of Limit\n";
	        return false;
	    }
	
	    if (!IsSeatNotReservation(SeatMatrix, Reservation.Row,Reservation.Seat))
	    {
	        cout << "\nFailed Booking. The Seat Is Reserved.\n";
	        return false;
	    }
	    
	    if(!AddDataLineToFile(filename,ConvertRecordToLine(Reservation))){
    		cout<<"\nFailed to save reservation to file .\n";
    		return false;
    	}
	
	   ReservationSeat(SeatMatrix, Reservation.Row, Reservation.Seat);

          vReservations.push_back(Reservation);

       return true;
	
	}
	
	
	void AddReservations(char** SeatMatrix,string filename,int TotalRow,int TotalColumn,vector<stReservation>& vReservations)
	{
					char Answer='y';
					
					do
					{
					
					   cout<<"Adding new Reservation : \n\n";
					   bool Success = AddNewReservation(SeatMatrix, filename, TotalRow, TotalColumn, vReservations);

					   
					   if (Success)
					   {
					       cout << "\nReservation Added Successfully.\n";
					   }
					   else
					   {
					       cout << "\nReservation Failed.\n";
					   }
					   
					   Answer = ReadChar("Do you want to add more Reservations (y/n)? ");
					}while(tolower(Answer)=='y');
					
	}
	
	void InitializeSeatFromReservation(stReservation Reservation,char **SeatMatrix,int TotalRow,int TotalColumn )
	{
			
			if(IsValidSeat(Reservation.Row,Reservation.Seat,TotalRow,TotalColumn))
			{
				SeatMatrix[Reservation.Row-1][Reservation.Seat-1]='X';
			}
			
	}
	
	void InitializeMatrixFromReservations(vector<stReservation>& vReservations,char** SeatMatrix,int TotalRow,int TotalColumn)
	{
	    FillMatrix(SeatMatrix, TotalRow, TotalColumn);
	
	    for (stReservation& Reservation : vReservations)
	    {
	        InitializeSeatFromReservation(Reservation, SeatMatrix, TotalRow, TotalColumn);
	    }
	}
	
	bool MarkReservationForCancleByID(string ID, vector <stReservation>& vReservations)
	{ 
				   for (stReservation & R : vReservations){ 
				 
				   if (R.ID == ID)
				   { 
				    R.MarkForCancle= true; 
				    return true; 
				   
				  } 
				  } 
				 
				 return false; 
				 
	}
	
	 void MarkAllReservationForCancle(vector <stReservation>& vReservations)
	{
		 	 for (stReservation & R : vReservations){ 
		 	     R.MarkForCancle= true; 
		 	 }
	}
	
	bool CancelReservationByID(char **SeatMatrix, vector <stReservation>& vReservations,string fileName)
	{ 
			   string ID=ReadReservationID();
			    stReservation Reservation; 
			    char Answer = 'n'; 
			
			    if (!FindReservationByID(ID,vReservations, Reservation)){ 
			 
			   cout << "\n Reservation with ID (" << ID << ") is NOT Found! \n"; 
			   return false;
			 
			 }
			 
			   DisplayReservationCard(Reservation); 
			   system("color 0C");
			   
			 
			   cout << "\n\n";
			   Answer=ReadChar("Are you sure you want Cancle Reservation ? n/y ?"); 
			   
			 
			   if (Answer == 'y' || Answer == 'Y') 
			   { 
			   if(MarkReservationForCancleByID(ID, vReservations)){
   				
			   SaveClientsDataToFile(fileName, vReservations); 
			 
			   vReservations = LoadReservationsDataFromFile(fileName); 
			   
			   
			    CancelReservationSeat(SeatMatrix,Reservation.Row,Reservation.Seat);
			 
			   cout << "\n\n Reservations Cancled Successfully. \n"; 
			   return true; 
			   
			  } 
	
			  cout<<"\n Cancle Operation cancelled\n";
			
			  return false;
			  
	} 
	}
	
	void CancelAllReservation(char **SeatMatrix,int Row,int Column,vector <stReservation>& vReservations,string fileName)
	{
		
	        if(vReservations.empty())
	        {
	        	cout<<"\nThere are no reservations to cancel\n";
	        	return;
	        }
		
		
				  system("color 0C");
				   cout << "\n\n";
				   char Answer=ReadChar("Are you sure you want Cancle All Reservation ? n/y ?"); 
				   
				if (Answer == 'y' || Answer == 'Y') 
				{ 
				MarkAllReservationForCancle(vReservations);
				SaveClientsDataToFile(fileName, vReservations); 
				vReservations.clear();
				FillMatrix(SeatMatrix,Row,Column);
				cout << "\n\n All reservations have been Cancled Successfully. \n"; 
				}
				
				else{
					system("color 0A");
			       	cout<<"\n Operation cancelled \n";
				}
	}
		
			
	
	  int TotalSeats(int Row,int Column)
	  {
	  		
	  		return Row*Column;
	  		
	  }
	  
	  int ReservedSeats(char **SeatMatrix,int Row,int Column )
	  {
	  		
	  		int counter=0;
	  		for(int i=0;i<Row;i++)
	  		{
	  				 		
	  		for(int j=0;j<Column;j++)
	  		{	 	
	  			if(SeatMatrix[i][j]=='X')
	  			counter++;		   
	  			}
	  		}
	  		return counter;
	  	}
	  	
	  	int AvailableSeats(char **SeatMatrix,int Row,int Column )
		{
		  		
		  		return TotalSeats(Row,Column)-ReservedSeats(SeatMatrix,Row,Column);
		}
		
		float OccupancyRate(char **SeatMatrix, int Row, int Column)
		{
		    int Total = TotalSeats(Row, Column);
		
		    if (Total == 0)
		        return 0;
		
		    float Rate = (static_cast<float>(
		        ReservedSeats(SeatMatrix, Row, Column)) / Total) * 100;
		
		    return Rate;
		}
		
		
		void DisplayStatistics(char **SeatMatrix,int Row,int Column)
		{
				      PrintHeader("RESERVATION STATISTICS");
					
					cout << "Total Seats : "<<TotalSeats(Row,Column)<<endl;
					cout << "Reserved Seats : "<<ReservedSeats(SeatMatrix,Row,Column)<<endl;
					cout << "Available  Seats : "<<AvailableSeats(SeatMatrix,Row,Column)<<endl;
					cout<<fixed<<setprecision(2);
					cout << "Occupancy Rate : "<<OccupancyRate(SeatMatrix,Row,Column)<<"%\n";
				
		}
	
	}
	
	

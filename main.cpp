#include <iostream>
#include"library.h"

using namespace std;

const string ReservationFileName = "Reservation.txt";
const string SizeFileName = "SizeFile.txt";

enum enMainMenueOptions
{
	eDisplayChart=1,
	eDisplaySeats=2,
	eReserveSeat=3,
	eCancelReservation=4,
	eFindReservation=5,
	eViewStatistics=6,
	eExit=7
};

enum enCancelMenu
{
	eCancelSpecific=1,
	eCancelAll=2,
	eShowMainMenue=3
	
};

enMainMenueOptions MainMenueChoice()
{
	short Choice;
		library::DisplayMenu();
		Choice=library::ReadMenuOption(7);
	  
    return (enMainMenueOptions)Choice;
    
}
enCancelMenu CancelMenuChoice()
{
	short Choice;
	  library::DisplayCancelMenu();
	  Choice=library::ReadMenuOption(3);
	  
	  return (enCancelMenu)Choice;
	  
}

void choose(enMainMenueOptions choice,char**SeatMatrix,int TotalRow,int TotalColumn,vector <stReservation>&vReservations)
{
	
	switch (choice) {
		case enMainMenueOptions::eDisplayChart:
			system("cls");
			
			library::DisplaySeatingChart(SeatMatrix,TotalRow,TotalColumn);
			library::ReturnToMenu();
			break;
			
		case enMainMenueOptions::eDisplaySeats:
			system("cls");
			library::DisplaySeatsInfo(ReservationFileName);
			library::ReturnToMenu();
			break;
			
		case enMainMenueOptions::eReserveSeat:
			system("cls");
			library::PrintHeader("Reserve a Seat");
			library::AddReservations(SeatMatrix,ReservationFileName,TotalRow,TotalColumn,vReservations);
			library::ReturnToMenu();
			break;
			
		case enMainMenueOptions::eCancelReservation:
			
		    break;
		    
		case enMainMenueOptions::eFindReservation:
			system("cls");
			library::PrintHeader("Find a Reservation");
			library::FindReservation(ReservationFileName);
			library::ReturnToMenu();
			
			break;
			
		case enMainMenueOptions::eViewStatistics:
			system("cls");
			library::DisplayStatistics(SeatMatrix,TotalRow,TotalColumn);
			library::ReturnToMenu();
			
			break;
			
	    case enMainMenueOptions::eExit:
	    	system("cls");
	    	library::PrintHeader("Program Ends :-)");
			
			
			
			break;
			
			
		default:
			cout<<"invalid choice\n";
			break;
	}
}

void Cancelchoose(enCancelMenu choice,char**SeatMatrix,int TotalRow,int TotalColumn,vector <stReservation>&vReservations){
	switch (choice) 
	{
		
		case enCancelMenu::eCancelSpecific:
			system("cls");
			library::PrintHeader("Cancel  Reservation ");
			library::CancelReservationByID(SeatMatrix,vReservations,ReservationFileName);
			library::GoBackToCancelMenue();
			break;
			
		case enCancelMenu::eCancelAll:
		system("cls");
		library::PrintHeader("Cancel All Reservations ");
		library::CancelAllReservation(SeatMatrix,TotalRow,TotalColumn,vReservations,ReservationFileName);
		library::GoBackToCancelMenue();
			break;
			
		case enCancelMenu::eShowMainMenue:
			 system("cls");
			 break;
			 
		default:
				cout<<"invalid choice\n";
			break;
	}
	
}




int main() {
	
	int TotalRow=0;
	int TotalColumn=0;

	
	if(!library::LoadSize(TotalRow,TotalColumn,SizeFileName))
	{
		cout << "\n===========================================\n";
		cout<<"\nThis Screen Appears Only In The First Use\n";
		cout << "\n===========================================\n";
		cout<<endl;
		cout<<"HALL CONFIGURATION \n\n";
		TotalRow=library::ReadPositiveNumber("Enter number of rows : ");
		TotalColumn=library::ReadPositiveNumber("Enter seats per row : ");
		
		if(library::StorageSize(TotalRow,TotalColumn,SizeFileName))
		
		cout << "\n===========================================\n";
		cout<<"\nHall Configuration Saved Successfully....\n";
		
		system("pause>0"); 
		
	}
	
		char**SeatMatrix=library::CreateMatrix(TotalRow,TotalColumn);
		vector <stReservation>vReservations=library::LoadReservationsDataFromFile(ReservationFileName);
		
	     library::InitializeMatrixFromReservations(vReservations,SeatMatrix,TotalRow,TotalColumn);
	     
	
	enMainMenueOptions MainChoice;
	enCancelMenu CancelChoice;
	
	do{
		
		system("cls");
		system("color 0F");
		MainChoice=MainMenueChoice();
		if(MainChoice==enMainMenueOptions::eCancelReservation){
			do{
				system("cls");
				system("color 0F");
				CancelChoice=CancelMenuChoice();
				Cancelchoose(CancelChoice,SeatMatrix,TotalRow,TotalColumn,vReservations);
			} while(CancelChoice!=enCancelMenu::eShowMainMenue);
		}	 
		else
		{
			
		choose(MainChoice,SeatMatrix,TotalRow,TotalColumn,vReservations);
		
		}
	}while(MainChoice!=enMainMenueOptions::eExit);
	
	library::DeleteMatrix(SeatMatrix,TotalRow);
	
	
	return 0;
	
	
	
}

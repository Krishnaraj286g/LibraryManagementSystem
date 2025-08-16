#include <iostream>
#include <vector>
#include <fstream>
#include <string>
using namespace std;
class LMS{
    private:
        int BId,Q;
        string BT,Auth;

    public:
        LMS(){}
        LMS(int bId,string bT,string auth,int q){
            BId = bId;
            BT = bT;
            Auth = auth;
            Q = q;
        }
        void AddBook(int BookId,string BookTit,string Auth,int Qunt){
            ofstream out("Library_Management_System.dat",ios::app);
            if(!out){
                cerr<<"\nError opening file for writing!\n";
                return;
            }
            out<<BookId<<","<<BookTit<<","<<Auth<<","<<Qunt<<"\n";
            out.close();
            cout<<"Book Added Successfully!\n";
        }

        void ViewAllBooks(){
            vector<LMS>Details;
            ifstream in("Library_Management_System.dat");
            if(!in){
                cout<<"Error opening file for reading!\n";
                return;
            }
            string bT, auth;
            int bId, q;
            cout << "\nID"<<"\t"<<"Title"<<"\t"<<"Author"<<"\t"<<"Qty\n-------------------------------------------------------------------\n";
            while (in >> bId)
            {
                char comma;
                in >> comma;
                getline(in,bT,',');
                getline(in,auth,',');
                in >> q;

                Details.push_back(LMS(bId,bT,auth,q));
            }

            for (auto &book : Details){
                cout<<book.BId<<"\t"<<book.BT<<"\t"<<book.Auth<<"\t"<<book.Q<<endl;
            }
            in.close();  

        }

        void SearchBId(int SearchId){
            vector<LMS>Details;
            ifstream in("Library_Management_System.dat");
            if(!in){
                cout<<"Error opening file for reading!\n";
                return;
            }
            string bT, auth;
            int bId, q;
            cout << "\nID\tTitle\tAuthor\tQty\n-------------------------------------------------------------------\n";
            while (in >> bId)
            {
                char comma;
                in >> comma;
                getline(in,bT,',');
                getline(in,auth,',');
                in >> q;

                Details.push_back(LMS(bId,bT,auth,q));
            }
            bool valid = false;
            for (auto &book : Details){
                if(book.BId == SearchId){
                    valid = true;
                }
             }

             string Result = (valid)?"\n---------------------------Book Found!------------------------------\n":"\n---------------------------Book Not Found!------------------------------\n";
             cout<<Result;

             for (auto &book : Details){
                if(book.BId == SearchId){
                cout<<"Book ID: "<<book.BId<<"\n"<<"Book Title: "<<book.BT<<"\n"<<"Author: "<<book.Auth<<"\n"<<"Quantity: "<<book.Q<<endl;
                }
             }
             if(valid){
                cout<<"\n-----------------------------------------------------------------------\n";
             }
            in.close();  


        }

        void SearchBT(string SearchTit){

            vector<LMS>Details;
            ifstream in("Library_Management_System.dat");
            if(!in){
                cout<<"Error opening file for reading!\n";
                return;
            }
            string bT, auth;
            int bId, q;
            cout << "\nID\tTitle\tAuthor\tQty\n-------------------------------------------------------------------\n";
            while (in >> bId)
            {
                char comma;
                in >> comma;
                getline(in,bT,',');
                getline(in,auth,',');
                in >> q;

                Details.push_back(LMS(bId,bT,auth,q));
            }
            bool valid = false;
            for (auto &book : Details){
                if(book.BT == SearchTit){
                    valid = true;
                }
             }

             string Result = (valid)?"\n---------------------------Book Found!------------------------------\n":"\n---------------------------Book Not Found!------------------------------\n";
             cout<<Result;

             for (auto &book : Details){
                if(book.BT == SearchTit){
                cout<<"Book ID: "<<book.BId<<"\n"<<"Book Title: "<<book.BT<<"\n"<<"Author: "<<book.Auth<<"\n"<<"Quantity: "<<book.Q<<endl;
                }
             }
             if(valid){
                cout<<"\n-----------------------------------------------------------------------\n";
             }
            in.close();  
        }

        void issueBook(int BId){
            vector<LMS>Details;
            ifstream in("Library_Management_System.dat");
            if(!in){
                cout<<"Error opening file for reading!\n";
                return;
            }
            string bT, auth;
            int bId, q;
            while (in >> bId)
            {
                char comma;
                in >> comma;
                getline(in,bT,',');
                getline(in,auth,',');
                in >> q;

                Details.push_back(LMS(bId,bT,auth,q));
            }
            bool valid = false;
            for (auto &book : Details){
                if(book.BId == BId){
                    if(book.Q > 0){
                    valid = true;
                }
            }
             }

             string Result = (valid)?"\n---------------------------Book Issued Successfully!------------------------------\n":"\n---------------------------Book Not Found!------------------------------\n";
             cout<<Result;
             for (auto &book : Details){
                if(book.BId == BId){
                        if(book.Q > 0){
                            book.Q-=1;
                            cout<<"Remaining Quantity: "<<book.Q;
                        }
                        else{
                            cout<<"No Stock availble!";
                        }
                    }
                }

                ofstream out("Library_Management_System.dat",ios::trunc);
                for(auto &book : Details){
                out<<book.BId<<","<<book.BT<<","<<book.Auth<<","<<book.Q<<"\n";
                }
                out.close();

             if(valid){
                cout<<"\n----------------------------------------------------------------------------------\n";
             }
            in.close();  
        }

        void ReturnBook(int BId){
             vector<LMS>Details;
            ifstream in("Library_Management_System.dat");
            if(!in){
                cout<<"Error opening file for reading!\n";
                return;
            }
            string bT, auth;
            int bId, q;
            while (in >> bId)
            {
                char comma;
                in >> comma;
                getline(in,bT,',');
                getline(in,auth,',');
                in >> q;

                Details.push_back(LMS(bId,bT,auth,q));
            }
            bool valid = false;
            for (auto &book : Details){
                if(book.BId == BId){
                    valid = true;
                }
             }

             string Result = (valid)?"\n---------------------------Book Returened Successfully!------------------------------\n":"\n---------------------------Book Not Found!------------------------------\n";
             cout<<Result;
             for (auto &book : Details){
                if(book.BId == BId){
                            book.Q+=1;
                            cout<<"Update Quantity: "<<book.Q;
                    }
                }

                ofstream out("Library_Management_System.dat",ios::trunc);
                for(auto &book : Details){
                out<<book.BId<<","<<book.BT<<","<<book.Auth<<","<<book.Q<<"\n";
                }
                out.close();

             if(valid){
                cout<<"\n----------------------------------------------------------------------------------\n";
             }
            in.close();
        }
};

int main(){
    LMS Lms;
    int choice;
    char cont;

    do{
    cout<<"\n==============================  Library Management System  ================================\n";
    cout << "\n1. Add Book\n2. View All Books\n3. Search Book by Id\n4. Issue Book\n5. Return Book\n6. Exit\nEnter Your Choice: ";
    cin>>choice;
    switch(choice)
    {
    case 1:{
        string BookTit,AuthName;
        int BookId,Qut;
        cout<<"\nEnter Book Id: ";
        cin>>BookId;
        cin.ignore();
        cout<<"\nEnter Book Title: ";
        getline(cin,BookTit);
        cout<<"\nEnter Book Author: ";
        getline(cin,AuthName);
        cout<<"\nEnter Book Quantity: ";
        cin>>Qut;

        Lms.AddBook(BookId,BookTit,AuthName,Qut);
        break;
    }
    case 2:{
        Lms.ViewAllBooks();
        break;
    }
    case 3:{
        cout<<"Search by:\n1. Book Id\n2. Book Title\nEnter your choice: ";
        cin>>choice;
        switch (choice){
        
        case 1:{
            int SearchId;
            cout<<"\nEnter Book Id to Find: \n";
            cin>>SearchId;
            Lms.SearchBId(SearchId);
            break;
        }
        case 2:{
            cin.ignore();
            string SearchTit;
            cout<<"\nEnter Book Title to Find: \n";
            getline(cin,SearchTit);
            Lms.SearchBT(SearchTit);
            break;
        }
        default:
            cout<<"Please check and Reenter your choice!\n";
            break;
        }
        break;
    }
    case 4:{
        int BId;
        cout<<"\nEnter Book Id to issue: ";
        cin>>BId;
        Lms.issueBook(BId);
        break;
    }
    case 5:{
        int BId;
        cout<<"\nEnter Book Id to return: ";
        cin>>BId;
        Lms.ReturnBook(BId);
        break;
    }
    case 6:
        cout<<"\n------------------------\nThankYou!\n--------------------------\n";
        break;
        
    
    default:
        cout<<"Please check and Reenter your choice!\n";
        break;
    }
cout<<"Do you want to continue!-- Y / N: ";
cin>>cont;

}while (choice < 6 && (cont == 'y' || cont == 'Y') );

cout<<"\n------------------------\nThankYou!\n-------------------------\n";

}
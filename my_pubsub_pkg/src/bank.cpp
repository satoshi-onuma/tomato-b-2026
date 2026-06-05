#include <iostream>
#include <string>

using namespace std;

class BankAccount{
private:
    int Balance;
public:

    void deposit(int credit);
    void withdraw(int credit);
    BankAccount(int init_balance);
};
BankAccount::BankAccount(int init_balance){
    Balance = init_balance;
     cout<< "残高："<<Balance<<endl;
}
void BankAccount::deposit(int credit){
    Balance += credit; 
     cout<< "残高："<<Balance<<endl;
}
void BankAccount::withdraw(int credit){
    if ((Balance -credit)>0){
        Balance -=credit;
        cout<< "残高："<<Balance<<endl;
    }else{
        cout<< "エラー"<<endl;
    }
}

int main(){
    BankAccount Satoshi(36);
    int credit =0;
    cin>>credit;
    Satoshi.deposit(credit);

    return 0;
}

#include <iostream>
#include <sstream>  
#include <exception>
#include <stdexcept>
#include <cassert>
#include <cctype>

using namespace std;

class BankAccount{
    public:
        static int lastId;
        static int accCount;
    
        int id;
        string iban;
        string ownerName;
        double balanceEur;
        bool isBlocked;

    public:
        BankAccount(string iban, string ownerName, double balanceEur, bool isBlocked){
            
            init(iban, ownerName, balanceEur, isBlocked);

        }

        BankAccount(string iban, string ownerName, double balanceEur){
            
             init(iban, ownerName, balanceEur, false);

        }
        ~BankAccount(){
            accCount--;
        }
    private:
        
        void init(string iban, string ownerName, double balanceEur, bool isBlocked){
            setIban(iban);
            setOwnerName(ownerName);
            setBalanceEur(balanceEur);
            this->isBlocked = isBlocked;
            setId();
            ++accCount;
        }

    public:
        void setId(){
            id = lastId++;
        }
        void setIban(string iban){
            if(iban.length() == 20){
                if(isalpha(iban[0]) && isalpha(iban[1])){
                    this->iban = iban;
                }
                else{
                    throw invalid_argument("Exception in BankAccount: IBAN must start with two letters");
                }       
            }
            else{
                throw invalid_argument("Exception in BankAccount: IBAN must be 20 characters!");
            }
        }
        void setOwnerName(string ownerName){
            this->ownerName = ownerName;
        }

        void setBalanceEur(double balanceEur){
            if(balanceEur > 0) this->balanceEur = balanceEur; else throw invalid_argument("Exception in BankcAccount: Balance must be positive!");
        }
        string getIban(){
            return iban;
        }
        string getOwnerName(){
            return ownerName;
        }
        double getBalanceEur(){
            return balanceEur;
        }
        bool getIsBlocked(){
            return isBlocked;
        }
        int getId(){
            return id;
        }
        string toString(){
            stringstream ss;

            ss << getIban() << " " << getOwnerName() << " " << getBalanceEur() << " " << (getIsBlocked() ? "Blocked": "Active") << " " << getId();
            return ss.str();
        }
        static int getAccCount(){
            return accCount;
        }

        
};

int BankAccount::lastId = 0;
int BankAccount::accCount = 0;

int main() {
    try {
        // test1
        BankAccount *a1 = new BankAccount("LT123456711111111111", "Matas", 100.0, true);
        assert(BankAccount::getAccCount() == 1);

        assert(a1->getIban() == "LT123456711111111111");
        assert(a1->getOwnerName() == "Matas");
        assert(a1->getBalanceEur() == 100.0);
        assert(a1->getIsBlocked() == true);

        string expected1 = string("LT123456711111111111 Matas 100 Blocked ") + to_string(a1->getId());
        assert(a1->toString() == expected1);

        // test4
        BankAccount *a2 = new BankAccount("LT123456711111111111", "Jonas", 200.0, false);
        assert(BankAccount::getAccCount() == 2);
        assert(a2->getId() > a1->getId());

        // test2
        a2->setOwnerName("Jonas2");
        assert(a2->getOwnerName() == "Jonas2");

        a2->isBlocked = true;
        assert(a2->getIsBlocked() == true);
        
        a2->setBalanceEur(999.99);
        assert(a2->getBalanceEur() == 999.99);

        a2->setIban("LT000000000000000000");
        assert(a2->getIban() == "LT000000000000000000");

        // test3 
        bool thrown = false;
        try {
            a2->setIban("A1123456711111111111");
            assert(false);
        } catch (const invalid_argument&) {
            thrown = true;
        }
        assert(thrown);

        thrown = false;
        try {
            a2->setBalanceEur(-1);
            assert(false);
        } catch (const invalid_argument&) {
            thrown = true;
        }
        assert(thrown);

        BankAccount* p1 = new BankAccount("LT111111111111111111", "Dynamic", 50.0, false);
        assert(BankAccount::getAccCount() == 3);
        assert(p1->getOwnerName() == "Dynamic");
        delete p1;
        assert(BankAccount::getAccCount() == 2);

        // test5
        BankAccount* arr = new BankAccount[3]{
            BankAccount("LT222222222222222222", "A", 10.0, false),
            BankAccount("LT333333333333333333", "B", 20.0, true),
            BankAccount("LT444444444444444444", "C", 30.0, false)
        };
        assert(BankAccount::getAccCount() == 5);

        delete[] arr;
        assert(BankAccount::getAccCount() == 2);

        delete a1;
        delete a2;

    }
    catch (...) {
        cerr << "Unknown exception!" << endl;
    }

    assert(BankAccount::getAccCount() == 0);

    cout << "All tests passed!" << endl;

    return 0;
}

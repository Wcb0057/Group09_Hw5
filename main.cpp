#include <iostream>
#include <cstdlib>
#include <cassert>
#include <ctime>

using namespace std;

// Constants

// Function prototypes
bool at_least_two_alive(bool A_alive, bool B_alive, bool C_alive);

void test_at_least_two_alive(void);

void Aaron_shoots1(bool& B_alive, bool& C_alive);

void test_Aaron_shoots1(void);

void Bob_shoots(bool& A_alive, bool& C_alive);

void test_Bob_shoots(void);


// Main function
int main() 
{
    srand(time(0));
    //test call for at_least_two_alive 
    bool Aaron_alive = true;
    bool Bob_alive = true;
    bool Charlie_alive = true;
    test_at_least_two_alive();
    cout << "\n";
    test_Aaron_shoots1(); 
    cout << "\n";
    test_Bob_shoots();
    cout << "\n";

    


}

// Function implementations
bool at_least_two_alive(bool A_alive, bool B_alive, bool C_alive)
{
    bool result = (A_alive + B_alive + C_alive) >= 2;                 //true = 1, false = 0, so if the value is >= 2, it is true
    return result;
}

void Aaron_shoots1(bool& B_alive, bool& C_alive)
{
    int shoot_target_result;

    if (B_alive && C_alive) 
    {
        //shoot charlie
        cout << "Aaron is shooting at Charlie...\n";

        shoot_target_result = rand() % 100;
        //cout << "Random number: " << shoot_target_result << endl;
        if (shoot_target_result < 33) 
        {
            C_alive = false;
            cout << "Charlie is dead.\n";
        }

        else 
        {
            cout << "Aaron misses.\n";
        }
    }

    else if (B_alive) 
    {
        //shoot bob: charlie is dead
        cout << "Aaron is shooting at Bob...\n";

        shoot_target_result = rand() % 100;
        //cout << "Random number: " << shoot_target_result << endl;
        if (shoot_target_result < 33) 
        {
            B_alive = false;
            cout << "Bob is dead.\n";
        }

        else 
        {
            cout << "Aaron misses.\n";
        }
    }

    else if (C_alive)
    {
        //shoot charlie, bob is dead 
        cout << "Aaron is shooting at Charlie...\n";

        shoot_target_result = rand() % 100;
        //cout << "Random number: " << shoot_target_result << endl;
        if (shoot_target_result < 33) 
        {
            C_alive = false;
            cout << "Charlie is dead.\n";
        }

        else 
        {
            cout << "Aaron misses.\n";
        }
    }

    else 
    {
        //do nothing, both are dead 
    }
}

void Bob_shoots(bool& A_alive, bool& C_alive)
{
    int shoot_target_result;

    if (A_alive && C_alive) 
    {
        //shoot charlie
        cout << "Bob is shooting at Charlie...\n";

        shoot_target_result = rand() % 100;
        cout << "Random number: " << shoot_target_result << endl;
        if (shoot_target_result < 50) 
        {
            C_alive = false;
            cout << "Charlie is dead.\n";
        }

        else 
        {
            cout << "Bob misses.\n";
        }
    }

    else if (A_alive) 
    {
        //shoot Aaron: charlie is dead
        cout << "Bob is shooting at Aaron...\n";

        shoot_target_result = rand() % 100;
        cout << "Random number: " << shoot_target_result << endl;
        if (shoot_target_result < 50) 
        {
            A_alive = false;
            cout << "Aaron is dead.\n";
        }

        else 
        {
            cout << "Bob misses.\n";
        }
    }

    else if (C_alive)
    {
        //shoot charlie, Aaron is dead 
        cout << "Bob is shooting at Charlie...\n";

        shoot_target_result = rand() % 100;
        cout << "Random number: " << shoot_target_result << endl;
        if (shoot_target_result < 50) 
        {
            C_alive = false;
            cout << "Charlie is dead.\n";
        }

        else 
        {
            cout << "Bob misses.\n";
        }
    }

    else 
    {
        //do nothing, both are dead 
    }
}



// Unit test implementations
void test_at_least_two_alive(void)
{
    cout << "Unit Testing 1: Function - at_least_two_alive()\n";

    cout << "Case 1: Aaron alive, Bob alive, Charlie alive\n";
    assert(true == at_least_two_alive(true, true, true));
    cout << "Case passed...\n";

    cout << "Case 2: Aaron dead, Bob alive, Charlie alive\n";
    assert(true == at_least_two_alive(false, true, true));
    cout << "Case passed...\n";

    cout << "Case 3: Aaron alive, Bob dead, Charlie alive\n";
    assert(true == at_least_two_alive(true, false, true));
    cout << "Case passed...\n";

    cout << "Case 4: Aaron alive, Bob alive, Charlie dead\n";
    assert(true == at_least_two_alive(true, true, false));
    cout << "Case passed...\n";

    cout << "Case 5: Aaron dead, Bob dead, Charlie alive\n";
    assert(false == at_least_two_alive(false, false, true));
    cout << "Case passed...\n";

    cout << "Case 6: Aaron dead, Bob alive, Charlie dead\n";
    assert(false == at_least_two_alive(false, true, false));
    cout << "Case passed...\n";

    cout << "Case 7: Aaron alive, Bob dead, Charlie dead\n";
    assert(false == at_least_two_alive(true, false, false));
    cout << "Case passed...\n";

    cout << "Case 8: Aaron dead, Bob dead, Charlie dead\n";
    assert(false == at_least_two_alive(false, false, false));
    cout << "Case passed...\n";
    

}

void test_Aaron_shoots1(void)
{
    cout << "Unit Testing 2: Function - Aaron_shoots1()\n";
    
    cout << "Case 1: Bob alive, Charlie alive\n";
    bool B_alive = true;
    bool C_alive = true;
    Aaron_shoots1(B_alive, C_alive);
    assert(B_alive == true);  //since both are alive, we're making sure that Bob's status is not changed (he won't be aimed at)
    cout << "Case passed...\n";

    cout << "Case 2: Bob dead, Charlie alive\n";
    B_alive = false;
    C_alive = true;
    Aaron_shoots1(B_alive, C_alive);
    assert(B_alive == false);   //Bob's status should not be changed. 
    cout << "Case passed...\n";


    cout << "Case 3: Bob alive, Charlie dead\n";
    B_alive = true;
    C_alive = false;
    Aaron_shoots1(B_alive, C_alive);
    assert(C_alive == false);   //Charlie's status should not be changed
    cout << "Case passed...\n";


}

void test_Bob_shoots(void)
{
    cout << "Unit Testing 3: Function - Bob_shoots()\n";
    
    cout << "Case 1: Aaron alive, Charlie alive\n";
    bool A_alive = true;
    bool C_alive = true;
    Bob_shoots(A_alive, C_alive);
    assert(A_alive == true);  //since both are alive, we're making sure that Aaron's status is not changed (he won't be aimed at)
    cout << "Case passed...\n";

    cout << "Case 2: Aaron dead, Charlie alive\n";
    A_alive = false;
    C_alive = true;
    Bob_shoots(A_alive, C_alive);
    assert(A_alive == false);   //Aaron's status should not be changed. 
    cout << "Case passed...\n";


    cout << "Case 3: Aaron alive, Charlie dead\n";
    A_alive = true;
    C_alive = false;
    Bob_shoots(A_alive, C_alive);
    assert(C_alive == false);   //Charlie's status should not be changed
    cout << "Case passed...\n";
}
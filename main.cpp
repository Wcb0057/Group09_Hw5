#include <iostream>
#include <cstdlib>
#include <cassert>
#include <ctime>

using namespace std;

// Constants
const int TOTAL_DUELS = 10000;
const int STRATEGY_ONE = 1;
const int STRATEGY_TWO = 2;
const double PERCENT = 100.0;

// Controls the shot-by-shot messages during tests and simulations.
bool show_shots = true;

// Function prototypes
bool at_least_two_alive(bool A_alive, bool B_alive, bool C_alive);
void test_at_least_two_alive(void);

void Aaron_shoots1(bool& B_alive, bool& C_alive);
void test_Aaron_shoots1(void);

void Bob_shoots(bool& A_alive, bool& C_alive);
void test_Bob_shoots(void);

void Charlie_shoots(bool& A_alive, bool& B_alive);
void test_Charlie_shoots(void);

void Aaron_shoots2(bool& B_alive, bool& C_alive);
void test_Aaron_shoots2(void);

// Main function
int main()
{
    srand(time(0));

    // Test call for at_least_two_alive
    bool Aaron_alive = true;
    bool Bob_alive = true;
    bool Charlie_alive = true;

    cout << "*** Welcome to the Duel Simulator ***\n\n";

    test_at_least_two_alive();
    cout << "\n";
    test_Aaron_shoots1();
    cout << "\n";
    test_Bob_shoots();
    cout << "\n";
    test_Charlie_shoots();
    cout << "\n";
    test_Aaron_shoots2();
    cout << "\n";

    int strategy_one_aaron_wins = 0;
    int strategy_two_aaron_wins = 0;

    // Keep the test messages visible, then silence individual shots
    // during the 20,000 duels so the Jenkins results are easy to read.
    show_shots = false;

    for (int strategy = STRATEGY_ONE; strategy <= STRATEGY_TWO; strategy++)
    {
        int aaron_wins = 0;
        int bob_wins = 0;
        int charlie_wins = 0;

        cout << "Running strategy " << strategy << " for "
             << TOTAL_DUELS << " duels...\n";

        for (int duel = 0; duel < TOTAL_DUELS; duel++)
        {
            // Everyone starts alive at the beginning of each duel.
            Aaron_alive = true;
            Bob_alive = true;
            Charlie_alive = true;

            while (at_least_two_alive(Aaron_alive, Bob_alive, Charlie_alive))
            {
                // Aaron goes first.
                if (Aaron_alive)
                {
                    if (strategy == STRATEGY_ONE)
                    {
                        Aaron_shoots1(Bob_alive, Charlie_alive);
                    }
                    else
                    {
                        Aaron_shoots2(Bob_alive, Charlie_alive);
                    }
                }

                // Bob goes second if he is alive and has an opponent.
                if (Bob_alive && (Aaron_alive || Charlie_alive))
                {
                    Bob_shoots(Aaron_alive, Charlie_alive);
                }

                // Charlie goes third if he is alive and has an opponent.
                if (Charlie_alive && (Aaron_alive || Bob_alive))
                {
                    Charlie_shoots(Aaron_alive, Bob_alive);
                }
            }

            // Each duel must end with exactly one winner.
            assert(Aaron_alive + Bob_alive + Charlie_alive == 1);

            if (Aaron_alive)
            {
                aaron_wins++;
            }
            else if (Bob_alive)
            {
                bob_wins++;
            }
            else
            {
                charlie_wins++;
            }
        }

        assert(aaron_wins + bob_wins + charlie_wins == TOTAL_DUELS);

        cout << fixed;
        cout.precision(2);

        cout << "Aaron won " << aaron_wins << "/" << TOTAL_DUELS
             << " duels or " << PERCENT * aaron_wins / TOTAL_DUELS << "%\n";

        cout << "Bob won " << bob_wins << "/" << TOTAL_DUELS
             << " duels or " << PERCENT * bob_wins / TOTAL_DUELS << "%\n";

        cout << "Charlie won " << charlie_wins << "/" << TOTAL_DUELS
             << " duels or " << PERCENT * charlie_wins / TOTAL_DUELS << "%\n\n";

        if (strategy == STRATEGY_ONE)
        {
            strategy_one_aaron_wins = aaron_wins;
        }
        else
        {
            strategy_two_aaron_wins = aaron_wins;
        }
    }

    if (strategy_two_aaron_wins > strategy_one_aaron_wins)
    {
        cout << "Strategy 2 was better for Aaron.\n";
    }
    else if (strategy_one_aaron_wins > strategy_two_aaron_wins)
    {
        cout << "Strategy 1 was better for Aaron.\n";
    }
    else
    {
        cout << "Both strategies gave Aaron the same number of wins.\n";
    }

    return 0;
}

// Function implementations
bool at_least_two_alive(bool A_alive, bool B_alive, bool C_alive)
{
    bool result = (A_alive + B_alive + C_alive) >= 2;
    // true = 1, false = 0, so if the value is >= 2, it is true
    return result;
}

void Aaron_shoots1(bool& B_alive, bool& C_alive)
{
    int shoot_target_result;

    if (B_alive && C_alive)
    {
        // Shoot Charlie
        if (show_shots)
            cout << "Aaron is shooting at Charlie...\n";

        shoot_target_result = rand() % 100;
        //cout << "Random number: " << shoot_target_result << endl;
        if (shoot_target_result < 33)
        {
            C_alive = false;
            if (show_shots)
                cout << "Charlie is dead.\n";
        }
        else
        {
            if (show_shots)
                cout << "Aaron misses.\n";
        }
    }
    else if (B_alive)
    {
        // Shoot Bob: Charlie is dead
        if (show_shots)
            cout << "Aaron is shooting at Bob...\n";

        shoot_target_result = rand() % 100;
        //cout << "Random number: " << shoot_target_result << endl;
        if (shoot_target_result < 33)
        {
            B_alive = false;
            if (show_shots)
                cout << "Bob is dead.\n";
        }
        else
        {
            if (show_shots)
                cout << "Aaron misses.\n";
        }
    }
    else if (C_alive)
    {
        // Shoot Charlie: Bob is dead
        if (show_shots)
            cout << "Aaron is shooting at Charlie...\n";

        shoot_target_result = rand() % 100;
        //cout << "Random number: " << shoot_target_result << endl;
        if (shoot_target_result < 33)
        {
            C_alive = false;
            if (show_shots)
                cout << "Charlie is dead.\n";
        }
        else
        {
            if (show_shots)
                cout << "Aaron misses.\n";
        }
    }
    else
    {
        // Do nothing, both are dead
    }
}

void Bob_shoots(bool& A_alive, bool& C_alive)
{
    int shoot_target_result;

    if (A_alive && C_alive)
    {
        // Shoot Charlie
        if (show_shots)
            cout << "Bob is shooting at Charlie...\n";

        shoot_target_result = rand() % 100;
        if (show_shots)
            cout << "Random number: " << shoot_target_result << endl;

        if (shoot_target_result < 50)
        {
            C_alive = false;
            if (show_shots)
                cout << "Charlie is dead.\n";
        }
        else
        {
            if (show_shots)
                cout << "Bob misses.\n";
        }
    }
    else if (A_alive)
    {
        // Shoot Aaron: Charlie is dead
        if (show_shots)
            cout << "Bob is shooting at Aaron...\n";

        shoot_target_result = rand() % 100;
        if (show_shots)
            cout << "Random number: " << shoot_target_result << endl;

        if (shoot_target_result < 50)
        {
            A_alive = false;
            if (show_shots)
                cout << "Aaron is dead.\n";
        }
        else
        {
            if (show_shots)
                cout << "Bob misses.\n";
        }
    }
    else if (C_alive)
    {
        // Shoot Charlie: Aaron is dead
        if (show_shots)
            cout << "Bob is shooting at Charlie...\n";

        shoot_target_result = rand() % 100;
        if (show_shots)
            cout << "Random number: " << shoot_target_result << endl;

        if (shoot_target_result < 50)
        {
            C_alive = false;
            if (show_shots)
                cout << "Charlie is dead.\n";
        }
        else
        {
            if (show_shots)
                cout << "Bob misses.\n";
        }
    }
    else
    {
        // Do nothing, both are dead
    }
}

void Charlie_shoots(bool& A_alive, bool& B_alive)
{
    // Charlie always hits. He picks Bob first if Bob is alive.
    if (B_alive)
    {
        B_alive = false;
        if (show_shots)
        {
            cout << "Charlie is shooting at Bob...\n";
            cout << "Bob is dead.\n";
        }
    }
    else if (A_alive)
    {
        A_alive = false;
        if (show_shots)
        {
            cout << "Charlie is shooting at Aaron...\n";
            cout << "Aaron is dead.\n";
        }
    }
}

void Aaron_shoots2(bool& B_alive, bool& C_alive)
{
    // On Aaron's first turn, both opponents are alive.
    if (B_alive && C_alive)
    {
        if (show_shots)
        {
            cout << "Aaron intentionally misses his first shot.\n";
            cout << "Both Bob and Charlie are alive.\n";
        }
        return;
    }

    // With one opponent left, Aaron uses his normal shot.
    Aaron_shoots1(B_alive, C_alive);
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
    assert(B_alive == true);  // Bob won't be aimed at.
    cout << "Case passed...\n";

    cout << "Case 2: Bob dead, Charlie alive\n";
    B_alive = false;
    C_alive = true;
    Aaron_shoots1(B_alive, C_alive);
    assert(B_alive == false);  // Bob's status should not be changed.
    cout << "Case passed...\n";

    cout << "Case 3: Bob alive, Charlie dead\n";
    B_alive = true;
    C_alive = false;
    Aaron_shoots1(B_alive, C_alive);
    assert(C_alive == false);  // Charlie's status should not be changed.
    cout << "Case passed...\n";
}

void test_Bob_shoots(void)
{
    cout << "Unit Testing 3: Function - Bob_shoots()\n";

    cout << "Case 1: Aaron alive, Charlie alive\n";
    bool A_alive = true;
    bool C_alive = true;
    Bob_shoots(A_alive, C_alive);
    assert(A_alive == true);  // Aaron won't be aimed at.
    cout << "Case passed...\n";

    cout << "Case 2: Aaron dead, Charlie alive\n";
    A_alive = false;
    C_alive = true;
    Bob_shoots(A_alive, C_alive);
    assert(A_alive == false);  // Aaron's status should not be changed.
    cout << "Case passed...\n";

    cout << "Case 3: Aaron alive, Charlie dead\n";
    A_alive = true;
    C_alive = false;
    Bob_shoots(A_alive, C_alive);
    assert(C_alive == false);  // Charlie's status should not be changed.
    cout << "Case passed...\n";
}

void test_Charlie_shoots(void)
{
    cout << "Unit Testing 4: Function - Charlie_shoots()\n";

    cout << "Case 1: Aaron alive, Bob alive\n";
    bool A_alive = true;
    bool B_alive = true;
    Charlie_shoots(A_alive, B_alive);
    assert(A_alive == true && B_alive == false);
    cout << "Case passed...\n";

    cout << "Case 2: Aaron dead, Bob alive\n";
    A_alive = false;
    B_alive = true;
    Charlie_shoots(A_alive, B_alive);
    assert(A_alive == false && B_alive == false);
    cout << "Case passed...\n";

    cout << "Case 3: Aaron alive, Bob dead\n";
    A_alive = true;
    B_alive = false;
    Charlie_shoots(A_alive, B_alive);
    assert(A_alive == false && B_alive == false);
    cout << "Case passed...\n";
}

void test_Aaron_shoots2(void)
{
    cout << "Unit Testing 5: Function - Aaron_shoots2()\n";

    cout << "Case 1: Bob alive, Charlie alive\n";
    bool B_alive = true;
    bool C_alive = true;
    Aaron_shoots2(B_alive, C_alive);
    assert(B_alive == true && C_alive == true);
    cout << "Case passed...\n";

    cout << "Case 2: Bob dead, Charlie alive\n";
    B_alive = false;
    C_alive = true;
    Aaron_shoots2(B_alive, C_alive);
    assert(B_alive == false);  // Charlie can be hit or missed. Bob stays dead.
    cout << "Case passed...\n";

    cout << "Case 3: Bob alive, Charlie dead\n";
    B_alive = true;
    C_alive = false;
    Aaron_shoots2(B_alive, C_alive);
    assert(C_alive == false);  // Bob can be hit or missed. Charlie stays dead.
    cout << "Case passed...\n";
}

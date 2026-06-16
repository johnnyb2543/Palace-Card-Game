#include <ctime>
#include <iostream>
#include <string_view>
#include <string>
#include <algorithm>
#include <array>
#include <vector>
#include <unordered_set>
#include <limits>

class Player;
class Pile;

std::vector<std::string_view> ranks = {"2","3","4","5","6","7","8","9","10","J","Q","K","A"};
std::vector<std::string_view> suits = {"♣","♦","♥","♠"};
std::vector<std::string_view> ranks_strings = {"two","three","four","five","six","seven","eight","nine","ten","jack","queen","king","ace"};
std::vector<std::string_view> suits_strings = {"club","diamond","heart","spade"};

std::vector<std::string_view> ranks_format1 = {"2 ","3 ","4 ","5 ","6 ","7 ","8 ","9 ","10","J ","Q ","K ","A "};
std::vector<std::string_view> ranks_format2 = {" 2"," 3"," 4"," 5"," 6"," 7"," 8"," 9","10"," J"," Q"," K"," A"};
int get_int_input(const std::string& prompt) {
    int value;
    std::cout << prompt;
    while (!(std::cin >> value)) {
        std::cout << "Please enter a valid integer: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return value;
}
class Card {
public:
    enum Rank {
        two,
        three,
        four,
        five,
        six,
        seven,
        eight,
        nine,
        ten,
        J,
        Q,
        K,
        A,
        Invalid, // 13 from 0 index
    };
    enum Suit {
        C,
        D,
        H,
        S,
        Invalid2, // 4 from 0 index
    };
    Rank m_rank;
    Suit m_suit;
    int m_index;
    Card(int rank, int suit, int index = 0) : m_rank(static_cast<Rank>(rank)) , m_suit(static_cast<Suit>(suit)) , m_index(index) {}
    Card() = default;
    bool operator==(const Card& card1) const { return m_rank == card1.m_rank && m_suit == card1.m_suit; }
    bool operator<=(const Card& card1) const {
        auto priority = [] (int rank) {
            if (rank == 13) return -1; //13 (Invalid card)
            switch (rank) {
                case 1: return 0; //3
                case 2: return 1; //4
                case 3: return 2; //5
                case 4: return 3; //6
                case 6: return 4; //8
                case 7: return 5; //9
                case 9: return 6; //J
                case 10: return 7; //Q
                case 11: return 8; //K
                case 12: return 9; //A
                case 0: return 10; //2
                case 5: return 11; //7
                case 8: return 12; //10
            }
            return 0;
        };
        return priority(m_rank) <= priority(card1.m_rank);
    }
    bool operator<(const Card& card1) const {
        auto priority = [] (int rank) {
            if (rank == 13) return -1; //13 (Invalid card)
            switch (rank) {
                case 1: return 0; //3
                case 2: return 1; //4
                case 3: return 2; //5
                case 4: return 3; //6
                case 6: return 4; //8
                case 7: return 5; //9
                case 9: return 6; //J
                case 10: return 7; //Q
                case 11: return 8; //K
                case 12: return 9; //A
                case 0: return 10; //2
                case 5: return 11; //7
                case 8: return 12; //10
            }
            return 0;
        };
        return priority(m_rank) < priority(card1.m_rank);
    }
    bool playable(const Pile& p) const;
};
struct Pile {
    std::vector<Card> pile;
    std::vector<Card> trash;
    void print_FU_card(std::string_view m_name= "") {
        if (pile.empty()) {
            std::cout << "The pile is empty. ";
            if (m_name == "opponent") std::cout << "Your opponent may place any card of his choosing.\n\n";
            else if (m_name != "") std::cout << "You may place any card of your choosing.\n\n";
        }
        else if (top_card().m_rank != 5) {
            print_pile();
            std::cout << '\n';
        }
        else if (pile.size() > 3 && top_card().m_rank == 5 && pile[pile.size() - 2].m_rank == 5 && pile[pile.size() - 3].m_rank == 5 && pile[pile.size() - 4].m_rank == 5) {
            if (pile.size() > 4) {
               print_pile(5);
            }
            else print_pile(4);
            std::cout << '\n';
        }
        else if (pile.size() > 2 && top_card().m_rank == 5 && pile[pile.size() - 2].m_rank == 5 && pile[pile.size() - 3].m_rank == 5) {
            if (pile.size() > 3) {
               print_pile(4);
            }
            else print_pile(3);
            std::cout << '\n';
        }
        else if (pile.size() > 1 && top_card().m_rank == 5 && pile[pile.size() - 2].m_rank == 5) {
            if (pile.size() > 2) {
               print_pile(3);
            }
            else print_pile(2);
            std::cout << '\n';
        }
        else if (!pile.empty() && top_card().m_rank == 5) {
            if (pile.size() > 1) {
               print_pile(2);
            }
            else print_pile();
            std::cout << '\n';
        }
    }
    const Card& operator[](int n) const {
        return pile[n];
    }
    void print_pile(int n = 1) {
        std::cout << "-Top of Pile-\n";
        if (n == 1) {
            std::cout << " _ _ _ _ \n";
            std::string_view rank = ranks_format1[top_card().m_rank];
            std::string_view suit = suits[top_card().m_suit];
            std::cout << "|" << rank << "     |\n";
            std::cout << "|       |\n";
            std::cout << "|   " << suit << "   |\n";
            std::cout << "|       |\n";
            rank = ranks_format2[top_card().m_rank];
            std::cout << "|     " << rank << "|\n";;
            std::cout << " ‾ ‾ ‾ ‾  \n";
        }
        else if (n == 2) {
            std::cout << " _ _  _ _ _ _ \n";
            std::string_view rank1 = ranks_format1[pile[pile.size() - 2].m_rank];
            std::string_view rank2 = ranks_format1[top_card().m_rank];
            std::string_view suit1 = suits[pile[pile.size() - 2].m_suit];
            std::string_view suit2 = suits[top_card().m_suit];
            std::cout << "|" << rank1 << "  |" << rank2 << "     |\n";
            std::cout << "|" << suit1 << "   |       |\n";
            std::cout << "|    |   " << suit2 << "   |\n";
            std::cout << "|    |       |\n";
            rank2 = ranks_format2[top_card().m_rank];
            std::cout << "|    |     " << rank2 <<"|\n";;
            std::cout << " ‾ ‾  ‾ ‾ ‾ ‾ \n";            
        }
        else if (n == 3) {
            std::cout << " _ _  _ _  _ _ _ _ \n";
            std::string_view rank1 = ranks_format1[pile[pile.size() - 3].m_rank];
            std::string_view rank2 = ranks_format1[pile[pile.size() - 2].m_rank];
            std::string_view rank3 = ranks_format1[top_card().m_rank];
            std::string_view suit1 = suits[pile[pile.size() - 3].m_suit];
            std::string_view suit2 = suits[pile[pile.size() - 2].m_suit];
            std::string_view suit3 = suits[top_card().m_suit];
            std::cout << "|" << rank1 << "  |" << rank2 << "  |" << rank3 << "     |\n";
            std::cout << "|" << suit1 << "   |" << suit2 << "   |       |\n";
            std::cout << "|    |    |   " << suit2 << "   |\n";
            std::cout << "|" << suit1 << "   |" << suit2 << "   |       |\n";
            rank3 = ranks_format2[top_card().m_rank];
            std::cout << "|" << rank1 << "  |" << rank2 << "  |     " << rank3 <<"|\n";;
            std::cout << " ‾ ‾  ‾ ‾  ‾ ‾ ‾ ‾ \n";   
        }
        else if (n == 4) {
            std::cout << " _ _  _ _  _ _  _ _ _ _ \n";
            std::string_view rank1 = ranks_format1[pile[pile.size() - 4].m_rank];
            std::string_view rank2 = ranks_format1[pile[pile.size() - 3].m_rank];
            std::string_view rank3 = ranks_format1[pile[pile.size() - 2].m_rank];
            std::string_view rank4 = ranks_format1[top_card().m_rank];
            std::string_view suit1 = suits[pile[pile.size() - 4].m_suit];
            std::string_view suit2 = suits[pile[pile.size() - 3].m_suit];
            std::string_view suit3 = suits[pile[pile.size() - 2].m_suit];
            std::string_view suit4 = suits[top_card().m_suit];
            std::cout << "|" << rank1 << "  |" << rank2 << "  |" << rank3 << "  |" << rank4 << "      |\n";
            std::cout << "|" << suit1 << "   |" << suit2 << "   |" << suit3 << "   |       |\n";
            std::cout << "|    |    |    |   " << suit2 << "   |\n";
            std::cout << "|" << suit1 << "   |" << suit2 << "   |" << suit3 << "   |       |\n";
            rank4 = ranks_format2[top_card().m_rank];
            std::cout << "|" << rank1 << "  |" << rank2 << "  |" << rank3 << "  |     " << rank4 <<"|\n";;
            std::cout << " ‾ ‾  ‾ ‾  ‾ ‾  ‾ ‾ ‾ ‾ \n";  
        }
        else if (n == 5) {
            std::cout << " _ _  _ _  _ _  _ _  _ _ _ _ \n";
            std::string_view rank1 = ranks_format1[pile[pile.size() - 5].m_rank];
            std::string_view rank2 = ranks_format1[pile[pile.size() - 4].m_rank];
            std::string_view rank3 = ranks_format1[pile[pile.size() - 3].m_rank];
            std::string_view rank4 = ranks_format1[pile[pile.size() - 2].m_rank];
            std::string_view rank5 = ranks_format1[top_card().m_rank];
            std::string_view suit1 = suits[pile[pile.size() - 5].m_suit];
            std::string_view suit2 = suits[pile[pile.size() - 4].m_suit];
            std::string_view suit3 = suits[pile[pile.size() - 3].m_suit];
            std::string_view suit4 = suits[pile[pile.size() - 2].m_suit];
            std::string_view suit5 = suits[top_card().m_suit];
            std::cout << "|" << rank1 << "  |" << rank2 << "  |" << rank3 << "  |" << rank4 << "  |" << rank5 << "      |\n";
            std::cout << "|" << suit1 << "   |" << suit2 << "   |" << suit3 << "   |" << suit4 << "    |       |\n";
            std::cout << "|    |    |    |    |   " << suit2 << "   |\n";
            std::cout << "|" << suit1 << "   |" << suit2 << "   |" << suit3 << "   |" << suit4 << "   |       |\n";
            rank5 = ranks_format2[top_card().m_rank];
            std::cout << "|" << rank1 << "  |" << rank2 << "  |" << rank3 << "  |" << rank4 << "  |     " << rank5 <<"|\n";;
            std::cout << " ‾ ‾  ‾ ‾  ‾ ‾  ‾ ‾  ‾ ‾ ‾ ‾ \n";  
        }
    }
    void bomb_pile() {
       std::cout << "Bomb's away!\n";
       std::cout << "Clearing pile...\n";
       if (pile.size() == 1) {
           trash.push_back(pile[0]);
           pile.erase(pile.begin());
       }
       else {
           trash.insert(trash.end(), pile.begin(), pile.begin() + pile.size());
           pile.erase(pile.begin(), pile.begin() + pile.size());
       }
       pile.clear();
    }
    void push_back(Card c) {
        pile.push_back(c);
    }
    void transfer_pile(std::vector<Card>& card_hand) {
        card_hand.insert(card_hand.end(), pile.begin(), pile.end());
        pile.clear();
    }
    const Card& top_card() const {
        static const Card invalid{13,4};
        return pile.empty() ? invalid : pile.back();
    }
    int size() const {
        return pile.size();
    }
};
void stdfindif(const std::vector<Card>& vec, const Pile& p) {
    int n = std::find_if(vec.begin(), vec.end(), [=] (const Card& c) {return c.playable(p);}) - vec.begin();
    std::cout << n << '\n';
}
bool Card::playable(const Pile& p) const {
    if (p.size() == 0) return true;
    else if (this->m_rank == 13) return false;
    else if (this->m_rank == 0) return true;
    else if (this->m_rank == 5) return true;
    else if (p.top_card().m_rank == 0) return true;
    else if (p.top_card().m_rank == 5) {
        if (p.size() >= 4  && p[p.size() - 2].m_rank == 5 && p[p.size() - 3].m_rank == 5 && p[p.size() - 4].m_rank == 5) {
            if (p.size() >= 5) {
                if (p[p.size() - 5].m_rank == 0) return true;
                else return p[p.size() - 5] <= *this;
            }
            else return true;
        }
        else if (p.size() >= 3  && p[p.size() - 2].m_rank == 5 && p[p.size() - 3].m_rank == 5) {
            if (p.size() >= 4) {
                if (p[p.size() - 4].m_rank == 0) return true;
                else return p[p.size() - 4] <= *this;
            }
            else return true;
        }
        else if (p.size() >= 2  && p[p.size() - 2].m_rank == 5) {
            if (p.size() >= 3) {
                if (p[p.size() - 3].m_rank == 0) return true;
                else return p[p.size() - 3] <= *this;
            }
            else return true;
        }
        else if (p.size() >=2) {
            if (p[p.size() - 2].m_rank == 0) return true;
            else return p[p.size() - 2] <= *this;
        }
        else return true;
    }
    else return p.top_card() <= *this;
}
class Game {
public:
    bool player_turn;
    bool gameOver;
    Game(Player* opponent, Player* mainplayer) : m_opponent (opponent) , m_mainplayer (mainplayer) , gameOver(false){}
    Player* m_opponent;
    Player* m_mainplayer;
    void decide_fp();
};
int suit_to_int(char suit) {
    if (suit == 'C') { return 0; }
    else if (suit == 'D') { return 1; }
    else if (suit == 'H') { return 2; }
    return 3;
}
void get_suit_rank(std::string_view card, int& rank, int& suit) {
    if (card[1] == '0') {
        rank = 8;
        suit = suit_to_int(card[2]);
    }
    else if (card[0] == 'J') {
        rank = 9;
        suit = suit_to_int(card[1]);
    }
    else if (card[0] == 'Q') {
        rank = 10;
        suit = suit_to_int(card[1]);
    }
    else if (card[0] == 'K') {
        rank = 11;
        suit = suit_to_int(card[1]);
    }
    else if (card[0] == 'A') {
        rank = 12;
        suit = suit_to_int(card[1]);
    }
    else {
        rank = card[0] - '2';
        suit = suit_to_int(card[1]);
    }
}
int rand_int(int n) {
     return (rand() % n);
}
class Stack {
public:
   std::vector<std::string_view> card_setup_stack = {"2C","2D","2H","2S","3C","3D","3H","3S","4C","4D","4H","4S","5C","5D","5H","5S","6C","6D","6H","6S","7C","7D","7H","7S","8C","8D","8H","8S","9C","9D","9H","9S","10C","10D","10H","10S","JC","JD","JH","JS","QC","QD","QH","QS","KC","KD","KH","KS","AC","AD","AH","AS"};
   std::vector<Card> card_stack;
   Stack() {
      for (int i = 0; i < 52; i++) {
          int rand_num = rand_int(52 - i);
          std::string_view card = card_setup_stack[rand_num];
          card_setup_stack.erase(card_setup_stack.begin() + rand_num);
          int rank, suit;
          get_suit_rank(card,rank,suit);
          card_stack.push_back(Card(rank, suit));
      }
   }
   Card pop() {
       Card c = card_stack.back();
       card_stack.pop_back();
       return c;
   }
   bool empty() {
       return card_stack.empty();
   }
   const Card& top() {
      return card_stack.back();
   }
};
class Player {
public:
    std::vector<Card> FD_vector = std::vector<Card>(3);
    std::vector<Card> FU_vector = std::vector<Card>(3);
    bool endgame = false;
    std::vector<Card> card_hand;
    std::string_view m_name;
    static inline int player_counter = 0;
    Game* m_game;
    Stack& m_stack;
    bool winner = false;
//public:
    Player(std::string_view name, Stack& stack) : m_name (name) , m_stack (stack) {
        player_counter++;
        FD_vector[0] = m_stack.pop();
        FD_vector[1] = m_stack.pop();
        FD_vector[2] = m_stack.pop();
        for (int i = 0; i < 6; i++) {
            card_hand.push_back(m_stack.pop());
        }
        if (player_counter == 1) {
            std::sort(card_hand.begin(),card_hand.end());
            FU_vector[0] = card_hand.back(); card_hand.pop_back();
    	    FU_vector[1] = card_hand.back(); card_hand.pop_back();
            FU_vector[2] = card_hand.back(); card_hand.pop_back();
            printFD(3);
            std::cout << "Your opponent is selecting his three face up cards...\n";
            print3FU();
            std::sort(card_hand.begin(), card_hand.end());
            number_card_hand();
        }
        else {
            printFD(3);
            print_card_hand();
            int card1 = -1, card2 = -1, card3 = -1;
            std::cout << "Please select the three cards that will go face up by their index.\n";
            card1 = get_int_input("Card 1 please: ");
            while (card1 < 0 || card1 > 5) {
                card1 = get_int_input("Invalid card index. Card 1 please: ");
            }
            card2 = get_int_input("Card 2 please: ");
            while (card2 < 0 || card2 > 5 || card2 == card1) {
                card2 = get_int_input("Invalid card index. Card 2 please ");
                if (card2 == card1) std::cout << "\nYou already entered that index.\n";
            }
            card3 = get_int_input("Card 3 please: ");
            while (card3 < 0 || card3 > 5 || card3 == card1 || card3 == card2) {
                card3 = get_int_input("Invalid card index. Card 3 please: ");
                if (card3 == card2 || card3 == card1) std::cout << "\nYou already entered that index.\n";
            }
            FU_vector[0] = *std::find_if(card_hand.begin(), card_hand.end(), [=] (const Card& c) { return c.m_index == card1; });
            FU_vector[1] = *std::find_if(card_hand.begin(), card_hand.end(), [=] (const Card& c) { return c.m_index == card2; });
            FU_vector[2] = *std::find_if(card_hand.begin(), card_hand.end(), [=] (const Card& c) { return c.m_index == card3; });
            std::erase_if(card_hand, [=] (const Card& c) { return c.m_index == card1; });
            std::erase_if(card_hand, [=] (const Card& c) { return c.m_index == card2; });
            std::erase_if(card_hand, [=] (const Card& c) { return c.m_index == card3; });
            print3FU();
            print_card_hand();
        }
    }
    void number_card_hand() {
        for (int i = 0; i < card_hand.size(); i++) {
            card_hand[i].m_index = i;
        }
    }
    void print_card_hand() {
        std::cout << "-------------Your hand of cards-------------\n";
        std::sort(card_hand.begin(),card_hand.end());
        number_card_hand();
        for (int i = 0; i < card_hand.size(); i += 4) {
            print_card_vec(card_hand, i);
        }
    }
    void print3FU() {
        if (m_name != "opponent") {
             std::cout << "-------Your 3 Face Up Cards----------\n";
        }
        else {
             std::cout << "-Your Opponent's 3 Face Up Cards-\n";
        }
        print_card_vec(FU_vector);
    }
    void printFD(int n) {
        if (n == 0) {
            std::cout << "No face down cards left.\n";
            return;
        }
        if (m_name != "opponent") {
             std::cout << "------Your Face Down Cards------\n";
        }
        else {
             std::cout << "-Your Opponent's Face Down Cards-\n";
        }
        if (n == 1) {
            std::cout << "    0    \n";
            std::cout << " _ _ _ _ \n";
            std::cout << "|-------|\n";
            std::cout << "|-------|\n";
            std::cout << "|-------|\n";
            std::cout << "|-------|\n";
            std::cout << "|-------|\n";
            std::cout << " ‾ ‾ ‾ ‾ \n";
        }
        else if (n == 2) {
            std::cout << "    0            1\n";
            std::cout << " _ _ _ _      _ _ _ _ \n";
            std::cout << "|-------|    |-------|\n";
            std::cout << "|-------|    |-------|\n";
            std::cout << "|-------|    |-------|\n";
            std::cout << "|-------|    |-------|\n";
            std::cout << "|-------|    |-------|\n";
            std::cout << " ‾ ‾ ‾ ‾      ‾ ‾ ‾ ‾ \n";
        }
        else {
            std::cout << "    0            1            2\n";
            std::cout << " _ _ _ _      _ _ _ _      _ _ _ _\n";
            std::cout << "|-------|    |-------|    |-------|\n";
            std::cout << "|-------|    |-------|    |-------|\n";
            std::cout << "|-------|    |-------|    |-------|\n";
            std::cout << "|-------|    |-------|    |-------|\n";
            std::cout << "|-------|    |-------|    |-------|\n";
            std::cout << " ‾ ‾ ‾ ‾      ‾ ‾ ‾ ‾      ‾ ‾ ‾ ‾\n";
        }
    }
    void print_card_vec(const std::vector<Card>& card_vec, int n = 0) const {
        int min = std::min<std::size_t>(n + 4, card_vec.size());
        std::string_view rank; std::string_view suit;
        if (card_vec[n].m_rank != 13) rank = ranks_format1[card_vec[n].m_rank];
        if (card_vec[n].m_suit != 4) suit = suits[card_vec[n].m_suit];
        if (!card_vec.empty()) {
            std::cout << "    " << n;
        }
        for (int i = n + 1; i < min; i++) {
            std::cout << "           " << i;
        }
        std::cout << '\n';
        std::cout << " _ _ _ _";
        for (int i = n + 1; i < min; i++) {
            std::cout << "     _ _ _ _";
        }
        std::cout << '\n';
        if (card_vec[n].m_rank != 13) std::cout << "|" << rank << "     |";
        else std::cout << "|-------|";
        for (int i = n + 1; i < min; i++) {
            if (card_vec[i].m_rank != 13) {
                rank = ranks_format1[card_vec[i].m_rank];
                std::cout << "   |" << rank <<"     |";
            }
            else std::cout << "   |-------|";
        }
        std::cout << '\n';
        if (card_vec[n].m_rank != 13) std::cout << "|       |";
        else std::cout << "|-------|";
        for (int i = n + 1; i < min; i++) {
            if (card_vec[i].m_rank != 13) std::cout << "   |       |";
            else std::cout << "   |-------|";
        }
        std::cout << '\n';
        if (card_vec[n].m_suit != 4) std::cout << "|" << "   " << suit << "   |";
        else std::cout << "|" << "-------|";
        for (int i = n + 1; i < min; i++) {
            if (card_vec[i].m_rank != 13) {
                suit = suits[card_vec[i].m_suit];
                std::cout << "   |   "  << suit << "   |";
            }
            else std::cout << "   |-------|";
        }
        std::cout << '\n';
        if (card_vec[n].m_rank != 13) std::cout << "|       |";
        else std::cout << "|-------|";
        for (int i = n + 1; i < min; i++) {
            if (card_vec[i].m_rank != 13) std::cout << "   |       |";
            else std::cout << "   |-------|";
        }
        std::cout << '\n';
        rank = ranks_format2[card_vec[n].m_rank];
        if (card_vec[n].m_rank != 13) std::cout << "|     " << rank << "|";
        else std::cout << "|-------|";
        for (int i = n + 1; i < min; i++) {
            if (card_vec[i].m_rank != 13) {
                rank = ranks_format2[card_vec[i].m_rank];
                std::cout << "   |     " << rank << "|";
            }
            else std::cout << "   |-------|";
        }
        std::cout << '\n';
        std::cout << " ‾ ‾ ‾ ‾";
        for (int i = n + 1; i < min; i++) {
            std::cout << "     ‾ ‾ ‾ ‾";
        }
        std::cout << '\n';
    }
    void print_opp_FU(const Player& opp) {
        if (opp.endgame) {
            std::cout << "Your opponent must place a faceup card.\n";
            std::cout << "Here are your opponent's faceup cards for reference.\n";
            opp.print_card_vec(opp.FU_vector);
        }
    }
    void no_card_procedure(Pile& p, bool b = 1) {
        if (endgame) endgame = !endgame;
        if (!m_game->player_turn) std::cout << "Your opponent must collect all " << p.size() << " cards from the pile.\n\n";
        else {
            if (b) print_card_hand();
            std::cout << "Better luck next time. You have to collect all " << p.size() << " cards from the pile.\n\n";
        }
        p.transfer_pile(card_hand);
        if (m_game->player_turn) print_card_hand();
        m_game->player_turn = !m_game->player_turn;
    }
    bool has_playable_card(const std::vector<Card>& cards_available, const Pile& p) {
         return std::any_of(cards_available.begin(), cards_available.end(), [=] (const Card& c) { return c.playable(p); });
    }
    void opponent_turn(Pile& p, const Player& player) {
        std::cout << "It's your opponent's turn.\n\n";
        p.print_FU_card(m_name);
        if (card_hand.empty()) {
            if (FU_vector[0].m_rank != 13 && FU_vector[1].m_rank != 13 && FU_vector[2].m_rank != 13) {
                std::cout << "He is now selecting from his face up cards.\n\n";
                print_card_vec(FU_vector);
                endgame = true;
                std::vector<Card> my_FU_sorted = FU_vector;
                std::sort(my_FU_sorted.begin(), my_FU_sorted.end());       
                std::vector<Card> opp_FU_sorted = player.FU_vector;
                opp_FU_sorted.erase(std::remove_if(opp_FU_sorted.begin(), opp_FU_sorted.end(), [] (const Card& c) { return c.m_rank == 13; }));
                std::sort(opp_FU_sorted.begin(), opp_FU_sorted.end());
                int first_playable_index = std::find_if(my_FU_sorted.begin(), my_FU_sorted.end(), [=] (const Card& c) { return c.playable(p); }) - my_FU_sorted.begin();
                int play_index = first_playable_index;
                if (!has_playable_card(FU_vector, p)) {
                    card_hand.push_back(FU_vector[play_index]);
                    no_card_procedure(p);
                    std::sort(card_hand.begin(), card_hand.end());
                    number_card_hand();
                }
                else if (player.endgame) {
                    bool play_cond = !(my_FU_sorted.back() <= opp_FU_sorted.back());
                    if (play_cond) {
                        while (play_index < FU_vector.size() && my_FU_sorted[play_index] <= opp_FU_sorted.back()) {
                            play_index++;
                        }
                        if (play_index == FU_vector.size()) play_index--;
                        play_index = std::find_if(FU_vector.begin(), FU_vector.end(), [=] (const Card& c) { return c == my_FU_sorted[play_index]; }) - FU_vector.begin();
                    }
                    else {
                        play_index = std::find_if(FU_vector.begin(), FU_vector.end(), [=] (const Card& c) { return c == my_FU_sorted[first_playable_index]; }) - FU_vector.begin();
                    }
                    std::string_view rank = ranks_strings[FU_vector[play_index].m_rank];
                    std::string_view suit = suits_strings[FU_vector[play_index].m_suit];
                    std::cout << "He has decided to play a";
                    if (rank == "one" || rank == "eight" || rank == "ace") std::cout << "n";
                    std::cout << " " << rank << " of " << suit << "s.\n\n";
                    p.push_back(FU_vector[play_index]);
                    if (FU_vector[play_index].m_rank == 8) {
                        p.bomb_pile();
                    }
                    else {
                        m_game->player_turn = !m_game->player_turn;
                    }
                }    
                else {
                    play_index = std::find_if(FU_vector.begin(), FU_vector.end(), [=] (const Card& c) { return c == my_FU_sorted[first_playable_index]; }) - FU_vector.begin();
                    std::string_view rank = ranks_strings[FU_vector[play_index].m_rank];
                    std::string_view suit = suits_strings[FU_vector[play_index].m_suit];
                    std::cout << "He has decided to play a";
                    if (rank == "one" || rank == "eight" || rank == "ace") std::cout << "n";
                    std::cout << " " << rank << " of " << suit << "s.\n\n";
                    p.push_back(FU_vector[play_index]);
                    if (FU_vector[play_index].m_rank == 8) {
                        p.bomb_pile();
                    }
                    else {
                        m_game->player_turn = !m_game->player_turn;
                    }
                 }    
                 FU_vector[play_index].m_rank = static_cast<Card::Rank>(13);
                 FU_vector[play_index].m_suit = static_cast<Card::Suit>(4);
            }    
            else if (FU_vector[0].m_rank == 13 && FU_vector[1].m_rank == 13 && FU_vector[2].m_rank == 13) {
                std::cout << "He is now selecting from his face down cards.\n\n";
                printFD(FD_vector.size());
                endgame = false;
                int FD_index = rand_int(FD_vector.size()-1);
                while (FD_vector[FD_index].m_rank == 13) {
                    FD_index = rand_int(FD_vector.size() - 1);
                }
                if (!FD_vector[FD_index].playable(p)) {
                    std::string_view rank = ranks_strings[FD_vector[FD_index].m_rank];
                    std::string_view suit = suits_strings[FD_vector[FD_index].m_suit];
                    std::cout << "He has decided to play a";
                    if (rank == "one" || rank == "eight" || rank == "ace") std::cout << "n";
                    std::cout << " " << rank << " of " << suit << "s.\n\n";
                    card_hand.push_back(FD_vector[FD_index]);
                    FD_vector.erase(FD_vector.begin() + FD_index);
                    no_card_procedure(p);
                    std::sort(card_hand.begin(), card_hand.end());
                    number_card_hand();
                }
                else {
                    std::string_view rank = ranks_strings[FD_vector[FD_index].m_rank];
                    std::string_view suit = suits_strings[FD_vector[FD_index].m_suit];
                    std::cout << "He has decided to play a";
                    if (rank == "one" || rank == "eight" || rank == "ace") std::cout << "n";
                    std::cout << " " << rank << " of " << suit << "s.\n\n";
                    p.push_back(FD_vector[FD_index]);
                    if (FD_vector[FD_index].m_rank == 8) {
                        p.bomb_pile();
                    }
                    else {
                        m_game->player_turn = !m_game->player_turn;
                    }
                    FD_vector.erase(FD_vector.begin() + FD_index);
                    printFD(FD_vector.size());
                    if (FD_vector.empty()) {
                        m_game->gameOver = true;
                        winner = true;
                    }
                }
            }
            else {
                endgame = true;
                std::cout << "He is now selecting from his faceup cards.\n\n";
                print_card_vec(FU_vector);
                std::vector<Card> my_FU_sorted = FU_vector;
                std::sort(my_FU_sorted.begin(), my_FU_sorted.end());
                my_FU_sorted.erase(std::remove_if(my_FU_sorted.begin(), my_FU_sorted.end(), [] (const Card& c) { return c.m_rank == 13; }));
                std::vector<Card> opp_FU_sorted = player.FU_vector;
                std::sort(opp_FU_sorted.begin(), opp_FU_sorted.end());
                int play_index;
                int first_playable_index = std::find_if(my_FU_sorted.begin(), my_FU_sorted.end(), [=] (const Card& c) { return c.playable(p); }) - my_FU_sorted.begin();
                if (first_playable_index == my_FU_sorted.size()) {
                    play_index = rand_int(3);
                    while (FU_vector[play_index].m_rank == 13) {
                        play_index = rand_int(3);
                    }
                    card_hand.push_back(FU_vector[play_index]);
                    no_card_procedure(p);
                    std::sort(card_hand.begin(), card_hand.end());
                    number_card_hand();
                }
                else {
                    play_index = std::find_if(FU_vector.begin(), FU_vector.end(), [=] (const Card& c) { return c == my_FU_sorted[first_playable_index]; }) - FU_vector.begin();
                    std::string_view rank = ranks_strings[FU_vector[play_index].m_rank];
                    std::string_view suit = suits_strings[FU_vector[play_index].m_suit];
                    std::cout << "He has decided to play a";
                    if (rank == "one" || rank == "eight" || rank == "ace") std::cout << "n";
                    std::cout << " " << rank << " of " << suit << "s.\n";
                    p.push_back(FU_vector[play_index]);
                    if (FU_vector[play_index].m_rank == 8) {
                        p.bomb_pile();
                    }
                    else {
                        m_game->player_turn = !m_game->player_turn;
                    }
                }
                FU_vector[play_index].m_rank = static_cast<Card::Rank>(13);
                FU_vector[play_index].m_suit = static_cast<Card::Suit>(4);
                int counter = 0;
                for (int i = 0; i < FU_vector.size(); i++) {
                    if (FU_vector[i].m_rank != 13) counter++;
                }
                if (counter) print_card_vec(FU_vector);
                else {
                    printFD(FD_vector.size());
                    endgame = false;
                }
                }
            }
        else if (!card_hand[card_hand.size() - 1].playable(p)) {
            no_card_procedure(p);
            std::sort(card_hand.begin(), card_hand.end());
            number_card_hand();
        }
        else {
            if (endgame) endgame = !endgame;
            int start_index, num_cards = 1;
            std::vector<Card> opp_FU_sorted = player.FU_vector;
            std::erase_if(opp_FU_sorted, [] (const Card& c) { return c.m_rank == 13; });
            std::sort(opp_FU_sorted.begin(), opp_FU_sorted.end());
            int first_playable_index = std::find_if(card_hand.begin(), card_hand.end(), [=] (const Card& c) { return c.playable(p); }) - card_hand.begin();
            start_index = first_playable_index;
            bool play_condition = !(card_hand[card_hand.size() - 1] <= opp_FU_sorted.back());
            bool play_condition2 = opp_FU_sorted[0].m_rank != 13 && opp_FU_sorted[1].m_rank != 13 && opp_FU_sorted[2].m_rank !=13;
            if (!opp_FU_sorted.empty() && play_condition && play_condition2 && player.endgame) {
                while (start_index < card_hand.size() && card_hand[start_index] <= opp_FU_sorted.back()) {
                    start_index++;
                }
                if (start_index == FU_vector.size()) start_index--;
            }
            else {
                int counter = start_index + 1;
                if (card_hand[start_index].m_rank != 8) {
                    while (counter <= card_hand.size() - 1 && card_hand[counter].m_rank == card_hand[start_index].m_rank) {
                        counter++;
                    }
                    if (counter > card_hand.size() - 1) counter--;
                }
                /*
                if (!opp.endgame) {
                    num_cards = counter - start_index + 1;
                }
                */
                num_cards = (counter == start_index) ? 1 : counter - start_index;
            }
            if (card_hand[start_index].m_rank == 8) {
                std::string_view rank = ranks_strings[card_hand[start_index].m_rank];
                std::string_view suit = suits_strings[card_hand[start_index].m_suit];
                std::cout << "He has decided to play a";
                if (rank == "one" || rank == "eight" || rank == "ace") std::cout << "n";
                std::cout << " " << rank << " of " << suit << "s.\n\n";
                p.pile.insert(p.pile.end(), card_hand.begin() + start_index, card_hand.begin() + start_index + num_cards);
                card_hand.erase(card_hand.begin() + start_index, card_hand.begin() + start_index + num_cards);
                p.bomb_pile();
            }
            else {
                std::string_view rank = ranks_strings[card_hand[start_index].m_rank];
                std::string_view suit = suits_strings[card_hand[start_index].m_suit];
                std::cout << "He has decided to play ";
                if (num_cards == 1) {
                    std::cout << "a";
                    if (rank == "one" || rank == "eight" || rank == "ace") std::cout << "n";
                    std::cout << " " << rank << " of " << suit << "s.\n\n";
                }
                else if (num_cards == 2) {
                    std::cout << "two " << rank;
                    if (rank == "six") std::cout << "e";
                    std::cout << "s.\n\n";
                }
                else if (num_cards == 3) {
                    std::cout << "three " << rank;
                    if (rank == "six") std::cout << "e";
                    std::cout << "s.\n\n";
                }
                else if (num_cards == 4) {
                    std::cout << "four " << rank;
                    if (rank == "six") std::cout << "e";
                    std::cout << "s.\n\n";
                }
                else std::cout << "uh oh.\n";
                p.pile.insert(p.pile.end(), card_hand.begin() + start_index, card_hand.begin() + start_index + num_cards);
                card_hand.erase(card_hand.begin() + start_index, card_hand.begin() + start_index + num_cards);
                m_game->player_turn = !m_game->player_turn;
            }
            pickup();
            if (card_hand.empty()) {
                int counter = 0;
                for (int i = 0; i < FU_vector.size(); i++) {
                     if (FU_vector[i].m_rank != 13) counter++;
                }
                if (counter) {
                    print_card_vec(FU_vector);
                    endgame = true;
                }
                else {
                    if (FD_vector.empty()) {
                        m_game->gameOver = true;
                        winner = true;
                    }
                    else {
                        printFD(FD_vector.size());
                    }
                    endgame = false;
                }
            }
            else {
                std::sort(card_hand.begin(), card_hand.end());
                number_card_hand();
            }
        }   
    }
    void player_turn(Pile& p, const Player& opp) {
         p.print_FU_card(m_name);
         std::cout << "Your turn\n\n";
         if (card_hand.empty()) {
             if (FU_vector[0].m_rank != 13 && FU_vector[1].m_rank != 13 && FU_vector[2].m_rank != 13) {
                 if (!endgame) endgame = !endgame;
                 std::cout << "You can now play one of your three faceup cards\n";
                 print3FU();
                 print_opp_FU(opp);
                 int FU_index = get_int_input("Please select the index corresponding to the card that you would like to play: ");
                 bool has_playable_card_var = has_playable_card(FU_vector, p);
                 bool wrong_choice = has_playable_card_var && !FU_vector[FU_index].playable(p);
                 while (FU_index < 0 || FU_index > 2 || wrong_choice) {
                     if (FU_index < 0 || FU_index > 2) FU_index = get_int_input("\nInvalid index. Try again. ");
                     else FU_index = get_int_input("\nYou have a valid card. Try again. ");
                     has_playable_card_var = has_playable_card(FU_vector, p);
                     wrong_choice = has_playable_card_var && !FU_vector[FU_index].playable(p);
                 }
                 if (!FU_vector[FU_index].playable(p)) {
                        card_hand.push_back(FU_vector[FU_index]);
                        no_card_procedure(p, 0);
                        pickup();
                        print_card_hand();
                 }
                 else {
                     std::string_view rank = ranks_strings[FU_vector[FU_index].m_rank];
                     std::string_view suit = suits_strings[FU_vector[FU_index].m_suit];
                     std::cout << "You have decided to play a";
                     if (rank == "one" || rank == "eight" || rank == "ace") std::cout << "n";
                     std::cout << " " << rank << " of " << suit << "s.\n\n";
                     p.push_back(FU_vector[FU_index]);
                     if (FU_vector[FU_index].m_rank == 8) {
                         p.bomb_pile();
                     }
                     else {
                         m_game->player_turn = !m_game->player_turn;
                     }
                 }
                 FU_vector[FU_index].m_rank = static_cast<Card::Rank>(13);
                 FU_vector[FU_index].m_suit = static_cast<Card::Suit>(4);
                 std::cout << "Your faceup cards: \n";
                 print_card_vec(FU_vector);
             }
             else if (FU_vector[0].m_rank == 13 && FU_vector[1].m_rank == 13 && FU_vector[2].m_rank == 13) {
                 if (endgame) endgame = !endgame;         
                 std::cout << "You can now play one of your face down cards.\n";
                 printFD(FD_vector.size());
                 int FD_index = get_int_input("Please select the index corresponding to the card that you would like to play: ");
                 while (FD_index < 0 || FD_index > FD_vector.size() - 1) {
                     FD_index = get_int_input("\nInvalid index. Try again. ");
                 }
                 std::string_view rank = ranks_strings[FD_vector[FD_index].m_rank];
                 std::string_view suit = suits_strings[FD_vector[FD_index].m_suit];
                 std::cout << "You have decided to play a";
                 if (rank == "one" || rank == "eight" || rank == "ace") std::cout << "n";
                 std::cout << " " << rank << " of " << suit << "s.\n\n";
                 if (!FD_vector[FD_index].playable(p)) {
                     card_hand.push_back(FD_vector[FD_index]);
                     FD_vector.erase(FD_vector.begin() + FD_index);
                     no_card_procedure(p,0);
                     pickup();
                     print_card_hand();
                 }
                 else {
                     p.push_back(FD_vector[FD_index]);
                     if (FD_vector[FD_index].m_rank == 8) {
                         p.bomb_pile();
                     }
                     else {
                         m_game->player_turn = !m_game->player_turn;
                     }
                     FD_vector.erase(FD_vector.begin() + FD_index);
                     printFD(FD_vector.size());
                     if (FD_vector.empty()) {
                        m_game->gameOver = true;
                        winner = true;
                     }
                 }
             }
             else {
                 if (!endgame) endgame = !endgame;
                 std::cout << "You can now play one of your faceup cards\n";
                 print_card_vec(FU_vector);
                 print_opp_FU(opp);
                 std::vector<bool> valid_indices(3);
                 for (int i = 0; i < FU_vector.size(); i++) {
                     if (FU_vector[i].m_rank != 13) {
                         valid_indices[i] = 1;
                     }
                 }
                 int FU_index = get_int_input("Please select the index corresponding to the face up card that you would like to play: ");
                 bool has_playable_card_var = has_playable_card(FU_vector, p);
                 bool wrong_choice = has_playable_card_var && !FU_vector[FU_index].playable(p);
                 while (valid_indices[FU_index] == 0 || FU_index < 0 || FU_index > 2 || wrong_choice) {
                     FU_index = get_int_input("\nInvalid index. Try again. ");
                     if (FU_index < 0 || FU_index > 2) FU_index = get_int_input("\nInvalid index. Try again. ");
                     else FU_index = get_int_input("\nYou have a valid card. Try again. ");
                     has_playable_card_var = has_playable_card(FU_vector, p);
                     wrong_choice = has_playable_card_var && !FU_vector[FU_index].playable(p);
                 }
                 if (!FU_vector[FU_index].playable(p)) {
                     card_hand.push_back(FU_vector[FU_index]);
                     no_card_procedure(p,0);
                     pickup();
                     print_card_hand();
                 }
                 else {
                     std::string_view rank = ranks_strings[FU_vector[FU_index].m_rank];
                     std::string_view suit = suits_strings[FU_vector[FU_index].m_suit];
                     std::cout << "You have decided to play a";
                     if (rank == "one" || rank == "eight" || rank == "ace") std::cout << "n";
                     std::cout << " " << rank << " of " << suit << "s.\n\n";
                     p.push_back(FU_vector[FU_index]);
                     if (FU_vector[FU_index].m_rank == 8) {
                         p.bomb_pile();
                     }
                     else {
                         m_game->player_turn = !m_game->player_turn;
                     }
                 }
                 FU_vector[FU_index].m_rank = static_cast<Card::Rank>(13);
                 FU_vector[FU_index].m_suit = static_cast<Card::Suit>(4);
                 int counter = 0;
                 for (int i = 0; i < FD_vector.size(); i++) {
                         if (FD_vector[i].m_rank != 13) counter++;
                 }
                 if (counter) print_card_vec(FU_vector);
                 else printFD(FD_vector.size());
                 if (counter == 2) endgame = false;
            }
            p.print_FU_card();
        }
        else if (!card_hand[card_hand.size() - 1].playable(p)) {
            no_card_procedure(p);
        }
        else {
            if (endgame) endgame = !endgame;
            print_card_hand();
            print_opp_FU(opp);
            std::cout << "You can now play your cards.\n";
            std::cout << "Please enter the index of the card whose rank you want to play.\n";
            std::cout << "If you are not playing a 10, then you will enter the number of cards of those rank that you will play.\n";
            std::cout << "Only cards with indices greater than the starting index will be considered.\n";
            int start_index = 1, num_cards = 1;
            start_index = get_int_input("Start index: ");
            bool play_condition = card_hand[start_index].playable(p);
            while (start_index < 0 || start_index > card_hand.size() - 1 || !play_condition) {
                if (start_index < 0 || start_index > card_hand.size() - 1) start_index = get_int_input("Invalid index. Try again. ");
                else start_index = get_int_input("You have a valid card. Try again. ");
                play_condition = card_hand[start_index].playable(p);
            }
            std::cout << "That's a valid start index.\n";
            if (card_hand[start_index].m_rank == 8) {
                std::string_view rank = ranks_strings[card_hand[start_index].m_rank];
                std::string_view suit = suits_strings[card_hand[start_index].m_suit];
                std::cout << "You have decided to play a";
                if (rank == "one" || rank == "eight" || rank == "ace") std::cout << "n";
                std::cout << " " << rank << " of " << suit << "s.\n\n";
                p.pile.insert(p.pile.end(), card_hand.begin() + start_index, card_hand.begin() + start_index + num_cards);
                card_hand.erase(card_hand.begin() + start_index, card_hand.begin() + start_index + num_cards);
                p.bomb_pile();
            }
            else if (start_index != card_hand.size() - 1 && card_hand[start_index + 1].m_rank == card_hand[start_index].m_rank) {
                
                int counter = start_index + 1;
                while (counter <= card_hand.size() - 1 && card_hand[start_index].m_rank == card_hand[counter].m_rank) {
                    counter++;
                }
                int num_cards_possible = counter - start_index;
                std::cout << "You can pick up to " << num_cards_possible << " cards.\n";
                std::cout << "Please enter the number of cards that you would like to play.\n";
                num_cards = get_int_input("Number of cards: ");
                while (num_cards < 1 || num_cards > num_cards_possible) {
                    num_cards = get_int_input("Please enter a valid number of cards: ");
                }
                std::string_view rank = ranks_strings[card_hand[start_index].m_rank];
                std::string_view suit = suits_strings[card_hand[start_index].m_suit];
                std::cout << "You have decided to play ";
                if (num_cards == 1) std::cout << "a " << rank << " of " << suit << "s.";
                else if (num_cards == 2) {
                    std::cout << "two " << rank;
                    if (rank == "six") std::cout << "e";
                    std::cout << "s.";
                }
                else if (num_cards == 3) {
                    std::cout << "three " << rank;
                    if (rank == "six") std::cout << "e";
                    std::cout << "s.";
                }
                else if (num_cards == 4) {
                    std::cout << "four " << rank;
                    if (rank == "six") std::cout << "e";
                    std::cout << "s.";
                }
                std::cout << '\n';
                p.pile.insert(p.pile.end(), card_hand.begin() + start_index, card_hand.begin() + start_index + num_cards);
                card_hand.erase(card_hand.begin() + start_index, card_hand.begin() + start_index + num_cards);
                m_game->player_turn = !m_game->player_turn;
            }
            else {
                std::string_view rank = ranks_strings[card_hand[start_index].m_rank];
                std::string_view suit = suits_strings[card_hand[start_index].m_suit];
                std::cout << "You have decided to play a";
                if (rank == "one" || rank == "eight" || rank == "ace") std::cout << "n";
                std::cout << " " << rank << " of " << suit << "s.\n\n";
                p.pile.insert(p.pile.end(), card_hand[start_index]);
                card_hand.erase(card_hand.begin() + start_index);
                m_game->player_turn = !m_game->player_turn;
            }
            pickup();
            if (card_hand.empty()) {
                int counter = 0;
                for (int i = 0; i < FU_vector.size(); i++) {
                     if (FU_vector[i].m_rank != 13) counter++;
                }
                if (counter) {
                    print3FU();
                    endgame = true;
                }
                else {
                    if (FD_vector.empty()) {
                        m_game->gameOver = true;
                        winner = true;
                    }
                    else {
                        printFD(FD_vector.size());
                    }
                    endgame = false;
                }
            }
            else {
                std::sort(card_hand.begin(), card_hand.end());
                number_card_hand();
                print_card_hand();
            }
            p.print_FU_card();
        }
    }
    void pickup() {
         int counter = 0;
         while (!m_stack.empty() && card_hand.size() < 3) {
             card_hand.push_back(m_stack.pop());
             counter++;
         }
         if (counter) {
             if (m_name == "opponent") std::cout << "Your opponent has picked up " << counter << " card";
             else std::cout << "You have picked up " << counter << " card";
             if (counter > 1) std::cout << "s";
             std::cout << " from the stack.\n\n";
         }
         else std::cout << "No need to pick up cards this round.\n\n";
    }
    
};
void Game::decide_fp() {
    int counter = 1;
    while (counter <= 12) {
        std::cout << "Does anyone have a card of rank " << ranks_strings[counter] << "?\n";
        if (std::any_of(m_mainplayer->card_hand.begin(),m_mainplayer->card_hand.end(),[=] (const Card& c) {return c.m_rank == counter;}))
        {
            std::cout << "You have a card of rank " << ranks_strings[counter] << ".\n";
            std::cout << "You get to move first, " << m_mainplayer->m_name << ".\n";
            player_turn = 1;
            break;
        }
        if (std::any_of(m_opponent->card_hand.begin(),m_opponent->card_hand.end(),[=] (const Card& c) {return c.m_rank == counter;}))
        {
            std::cout << "Your opponent has a card of rank " << ranks_strings[counter] << ".\n";
            std::cout << "Your opponent gets to move first.\n";
            player_turn = 0;
            break;
        }
        counter++;
    }
}
void print_rules() {
     std::cout << "------Rules------\n";
     std::cout << "This game is called Palace.\n";
     std::cout << "My name is John. I grew up playing Palace with my siblings. I hope you enjoy playing against me.\n";
     std::cout << "First things first. Each player is dealt out nine cards face down.\n";
     std::cout << "The rest of the cards will be placed to the side and these are called the deck.\n";
     std::cout << "Each player randomly selects three cards to be played during the end of the game.\n";
     std::cout << "Lay these out horizontally, like so: 🂠 🂠 🂠\n";
     std::cout << "Now look at your cards. I will explain the general format of the game.\n";
     std::cout << "Each player takes turns playing cards on top of the 'pile'. The pile will be a heap of face up cards.\n";
     std::cout << "You must play one or more cards of the same rank that is the same or higher as the face up card of the pile.\n";
     std::cout << "Higher in this sense means the lowest card is a 2 and the highest card is an ace.\n";
     std::cout << "There are also wild cards, including the seven, ten, and two. They can be placed on anything.\n";
     std::cout << "The seven is a mirror. It will mirror any value that is below it.\n";
     std::cout << "E.g. a seven of hearts placed on a two of clubs will be equal to that two of clubs.\n";
     std::cout << "A seven placed on no other card will mimic a two.\n";
     std::cout << "Multiple sevens will just mimic whatever card is underneath the lowest one.\n";
     std::cout << "If there are multiple sevens, they will be displayed, along with the card underneath them, if necessary.\n";
     std::cout << "Note that a two is a wild card and can be placed on any card, even an Ace.\n";
     std::cout << "The effect of the two is to reset the pile. Since two is the lowest, any card may be placed on top.\n";
     std::cout << "Then there is a ten, which is the bomb. The ten will take the pile cards and set them to the side.\n";
     std::cout << "Those cards are now out of the game.\n";
     std::cout << "Some other general rules...\n";
     std::cout << "Any time you have less than three cards, you must take from the deck of cards until you have three.\n";
     std::cout << "If you place a ten and bomb the cards, it is your turn again.\n";
     std::cout << "If you do not have a card that is higher than the pile's faceup card, you must pickup the pile.\n";
     std::cout << "...\n";
     std::cout << "Now.. back to those six cards that were left over.\n";
     std::cout << "Place the three 'best' cards out of those six on top of each of the three facedown cards.\n";
     std::cout << "These six cards will come into play at the end of the game, which I will now explain.\n";
     std::cout << "The game of placing down cards and picking up while under three will continue until someone runs out of cards in their hand, and the deck is empty. In this case, they may play one and only one of the three faceup cards.\n";
     std::cout << "If they do not a faceup card they can play, they can pickup the pile along with one of their faceup cards.\n";
     std::cout << "Players can only play faceup cards if their hand is empty again.\n";
     std::cout << "Once their hand is empty and the faceup cards are played, they can play a facedown card at random.\n";
     std::cout << "If the facedown card is not playable on the pile, they must pickup the pile along with their facedown card.\n";
     std::cout << "The game ends when someone gets rid of all their cards.\n";
     std::cout << "Good luck!\n";
} 
void check_duplicates(std::vector<Card>& opponent, std::vector<Card>& player, std::vector<Card>& pile) {
    int counter = 1;
    if (!opponent.empty()) {
        int first_val = opponent[0].m_rank;
        for (int i = 1; i < opponent.size(); i++) {
            if (counter > 4) {
                for (int j = 0; j < 10; j++) std::cout << "opponent.\n";
            }
            if (opponent[i].m_rank == first_val) counter++;
            else {
                counter = 1;
                first_val = opponent[i].m_rank;
            }
        }
    }
    counter = 1;
    if (!player.empty()) {
        int first_val = player[0].m_rank;
        for (int i = 1; i < player.size(); i++) {
            if (counter > 4) {
                for (int j = 0; j < 10; j++) std::cout << "player.\n";
            }
            if (player[i].m_rank == first_val) counter++;
            else {
                counter = 1;
                first_val = player[i].m_rank;
            }
        }
    }
    counter = 1;
    if (!pile.empty()) {
        std::vector<Card> sorted_pile = pile;
        std::sort(sorted_pile.begin(), sorted_pile.end());
        int first_val = sorted_pile[0].m_rank;
        for (int i = 1; i < sorted_pile.size(); i++) {
            if (counter > 4) {
                for (int j = 0; j < 10; j++) std::cout << "pile.\n";
            }
            if (sorted_pile[i].m_rank == first_val) counter++;
            else {
                counter = 1;
                first_val = sorted_pile[i].m_rank;
            }
        }
    }
}
void startgame() {
    std::cout << "Welcome to Palace! What's your name: ";
    std::string name;
    std::cin >> name;
    char rules_affirmation;
    while (true) {
        std::cout << "Would you like to see the rules? (Y/N) ";
        std::cin >> rules_affirmation;
        rules_affirmation = std::tolower(rules_affirmation);
        
        if (rules_affirmation == 'y' || rules_affirmation == 'n') break;
        std::cout << "Invalid input. Please enter y or n. ";
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n');
    }
    if (rules_affirmation == 'y') {
        print_rules();
        char continue_affirmation;
        while (true) {
            std::cout << "Would you like to continue? Enter c to confirm. ";
            std::cin >> continue_affirmation;
            continue_affirmation = std::tolower(continue_affirmation);
            if (continue_affirmation == 'c') break;
            std::cout << "Invalid input. Please enter c. ";
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n');
        }
    }
    std::cout << "Thank you for coming, " << name  << "! The Dealer will now deal out the cards to you and your opponent.\n";
    std::cout << "Shuffling... Dealing... Opponent getting ready... Laying down face cards...\n";
    Stack s;
    Player opponent("opponent", s);
    Player player1(name, s);
    Game game(&opponent, &player1);
    opponent.m_game = &game;
    player1.m_game = &game;
    game.decide_fp();
    Pile pile = {};
    int i = 1;
    int FU_vector_o = std::count_if(opponent.FU_vector.begin(), opponent.FU_vector.end(), [] (const Card& c) { return c.m_rank != 13; });
    int FU_vector_p = std::count_if(player1.FU_vector.begin(), player1.FU_vector.end(), [] (const Card& c) { return c.m_rank != 13; });
    while (!game.gameOver) {
        std::cout << "\n\033[4mRound " << i << "\033[0m\n\nStack size: " << s.card_stack.size() << "\nPile size: " << pile.size();
        std::cout << "\nOpponent hand size: " << opponent.card_hand.size();
        std::cout <<"\nPlayer hand size: " << player1.card_hand.size();
        std::cout << "\nOpponent # face up cards: " << FU_vector_o;
        std::cout << "\nPlayer # face up cards: " << FU_vector_p;
        std::cout << "\nOpponent # face down cards: " << opponent.FD_vector.size();
        std::cout << "\nPlayer # face down cards: " << player1.FD_vector.size();
        std::cout << "\n\n";
        if (game.player_turn) {
            player1.player_turn(pile, opponent); //change later
        }
        else opponent.opponent_turn(pile, player1);
        i++;
        FU_vector_o = std::count_if(opponent.FU_vector.begin(), opponent.FU_vector.end(), [] (const Card& c) { return c.m_rank != 13; });
        FU_vector_p = std::count_if(player1.FU_vector.begin(), player1.FU_vector.end(), [] (const Card& c) { return c.m_rank != 13; });
        if (opponent.card_hand.size() + player1.card_hand.size() + s.card_stack.size() + pile.pile.size() + pile.trash.size() + opponent.FD_vector.size() + player1.FD_vector.size() + FU_vector_o + FU_vector_p != 52) {
            for (int i = 0; i < 100; i++) std::cout << "The total number of cards is not 52. Error.";
        }
        //
        char continue_affirmation;
        while (true) {
            std::cout << "The round has ended. Are you ready to continue? Enter c to continue. ";
            std::cin >> continue_affirmation;
            continue_affirmation = std::tolower(continue_affirmation);
            if (continue_affirmation == 'c')
	    {
                std::cout << "\n-------------------------------------------------------------------------\n";
	        break;
            }
            std::cout << "Invalid input. Please enter c when you're ready. ";
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n');
        }
        
    }
    if (player1.winner == true) std::cout << "You win!\n";
    else std::cout << "You lost. Better luck next time!\n";
}

int main() {
     srand(time(NULL));
     startgame();
}

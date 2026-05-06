#include <iostream>
#include <vector>
#include <list>
#include <algorithm>
#include <chrono>
#include <iomanip>

using namespace std;
using namespace chrono;

// Вспомогательные функции
void printOrder(const vector<int>& order, const string& title) {
    cout << title << ": ";
    for (int m : order) cout << (m == 0 ? "С" : "Б") << " ";
    cout << endl;
}

// ==================== СПОСОБ 1: МАССИВ (vector) ====================
bool simulateArray(const vector<int>& order, int S, int K, int L) {
    vector<int> mice = order;
    
    // Ищем индекс первой серой мыши
    int idx = -1;
    for(int i = 0; i < (int)mice.size(); ++i) {
        if(mice[i] == 0) { idx = i; break; }
    }
    if (idx == -1) return false;

    while ((int)mice.size() > K + L) {
        // Считаем S-ю мышь. Текущая (idx) — это 1-я. Нужно пройти еще S-1 шагов.
        idx = (idx + S - 1) % mice.size();
        mice.erase(mice.begin() + idx);
        // После удаления idx указывает на следующую мышь, что и нужно для нового круга
        if (mice.empty()) break;
        idx %= mice.size(); 
    }

    int gray = 0, white = 0;
    for (int m : mice) {
        if (m == 0) gray++;
        else white++;
    }
    return (gray == K && white == L);
}

// ==================== СПОСОБ 2: СВЯЗАННЫЙ СПИСОК ====================
struct Node {
    int value;
    Node* next;
    Node(int val) : value(val), next(nullptr) {}
};

bool simulateLinkedList(const vector<int>& order, int S, int K, int L) {
    if (order.empty()) return false;
    
    Node* head = new Node(order[0]);
    Node* prev = head;
    for (size_t i = 1; i < order.size(); i++) {
        Node* node = new Node(order[i]);
        prev->next = node;
        prev = node;
    }
    prev->next = head;

    Node* current = head;
    Node* previous = prev;
    
    // Ищем первую серую
    bool foundGray = false;
    for(size_t i = 0; i < order.size(); ++i) {
        if (current->value == 0) { foundGray = true; break; }
        previous = current;
        current = current->next;
    }
    if (!foundGray) { /* Очистка и выход */ }

    int size = order.size();
    while (size > K + L) {
        for (int step = 1; step < S; step++) {
            previous = current;
            current = current->next;
        }
        previous->next = current->next;
        delete current;
        current = previous->next;
        size--;
    }

    int gray = 0, white = 0;
    Node* temp = current;
    for (int i = 0; i < size; i++) {
        if (temp->value == 0) gray++;
        else white++;
        temp = temp->next;
    }

    // Очистка памяти
    for (int i = 0; i < size; i++) {
        Node* toDelete = current;
        current = current->next;
        delete toDelete;
    }

    return (gray == K && white == L);
}

// ==================== СПОСОБ 3: STL LIST ====================
bool simulateSTL(const vector<int>& order, int S, int K, int L) {
    list<int> mice(order.begin(), order.end());
    auto it = mice.begin();
    
    // Ищем первую серую
    while (it != mice.end() && *it != 0) ++it;
    if (it == mice.end()) return false;

    while ((int)mice.size() > K + L) {
        for (int step = 1; step < S; step++) {
            ++it;
            if (it == mice.end()) it = mice.begin();
        }
        it = mice.erase(it);
        if (it == mice.end()) it = mice.begin();
    }

    int gray = 0, white = 0;
    for (int m : mice) {
        if (m == 0) gray++; else white++;
    }
    return (gray == K && white == L);
}

// Функция поиска (общая для всех методов)
vector<int> findOrder(int N, int M, int S, int K, int L, 
                      bool (*simulate)(const vector<int>&, int, int, int),
                      long long& timeMs) {
    vector<int> base;
    for (int i = 0; i < N; i++) base.push_back(0); // Серые
    for (int i = 0; i < M; i++) base.push_back(1); // Белые
    sort(base.begin(), base.end());

    auto start = high_resolution_clock::now();
    do {
        if (simulate(base, S, K, L)) {
            auto end = high_resolution_clock::now();
            timeMs = duration_cast<milliseconds>(end - start).count();
            return base;
        }
    } while (next_permutation(base.begin(), base.end()));

    auto end = high_resolution_clock::now();
    timeMs = duration_cast<milliseconds>(end - start).count();
    return {};
}

int main() {
    // Данные для теста (небольшие, чтобы работал перебор)
    setlocale(LC_ALL, "ru_RU.UTF-8");
    int N = 5, M = 5, S = 3, K = 2, L = 1;

    cout << "Введите параметры (N M S K L): ";
    if (!(cin >> N >> M >> S >> K >> L)) return 0;

    long long t1, t2, t3;
    vector<int> r1 = findOrder(N, M, S, K, L, simulateArray, t1);
    vector<int> r2 = findOrder(N, M, S, K, L, simulateLinkedList, t2);
    vector<int> r3 = findOrder(N, M, S, K, L, simulateSTL, t3);

    cout << "\nРезультаты:\n";
    cout << "1. Vector: " << t1 << " ms. "; if(!r1.empty()) printOrder(r1, "Порядок"); else cout << "Не найден\n";
    cout << "2. List:   " << t2 << " ms. "; if(!r2.empty()) printOrder(r2, "Порядок"); else cout << "Не найден\n";
    cout << "3. STL:    " << t3 << " ms. "; if(!r3.empty()) printOrder(r3, "Порядок"); else cout << "Не найден\n";
    cout << "\nВсе расчеты завершены." << endl;
    cout << "Автор: Бурзиев Иван Сергеевич, 090304-РПИа-о25" << endl << flush;
    cout << "\nНажмите Enter, чтобы выйти...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
    cin.get(); 

    return 0;
}

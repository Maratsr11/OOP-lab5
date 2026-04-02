#include<iostream>
#include <stdio.h>
#include <stdlib.h>
#include "pattern.h"
#include <vector>
#include <list>
using namespace std;

enum class PastaColor : int
{
    White,
    Green,
    Red,
    Unknown
};

class Pasta {
protected:
    int cooking_time;
    PastaColor colorPasta;
    int thickness;
    bool premium;
public:
    Pasta(int h, string m, int s);
    Pasta(PastaColor color) :cooking_time(12), colorPasta(color), thickness(2), premium(false) {
        premium = static_cast<bool>(rand() % 2);
    }
    ~Pasta() {};
    bool isPremium() const { return premium; }

    PastaColor GetColor() const { return colorPasta; }

    virtual void checkQuality()
    {
        if (isPremium())
        {
            cout << "This is high-quality premium pasta ";
        }
        else
        {
            cout << "This is regular quality pasta ";
        }
    }
};

class CheapPasta : public Pasta {
public:
    CheapPasta();
    ~CheapPasta() {}
    void checkQuality() override;
};

CheapPasta::CheapPasta() : Pasta(PastaColor::White) {
}

void CheapPasta::checkQuality()
{
    Pasta::checkQuality();
    cout << "cheap pasta quality checked" << endl;
}

class RegularPasta : public Pasta {
protected:
    bool egg_added;
public:
    void checkQuality() override;
    RegularPasta() : Pasta(PastaColor::Green) {};
    ~RegularPasta() {}
};

void RegularPasta::checkQuality()
{
    Pasta::checkQuality();
    cout << "regular pasta quality checked" << endl;
}

class PremiumPasta : public Pasta {
protected:
    int price;
public:
    PremiumPasta() : Pasta(PastaColor::Red) {};
    ~PremiumPasta() {}
    void checkQuality() override;
};

void PremiumPasta::checkQuality()
{
    Pasta::checkQuality();
    cout << "premium pasta quality checked" << endl;
}

enum class PastaType : int
{
    PremiumPasta = 1,
    RegularPasta = 2,
    CheapPasta = 3,
    Undefined = 0
};

Pasta* createPasta(PastaType i) {
    Pasta* newPasta = nullptr;
    if (i == PastaType::CheapPasta) {
        newPasta = new CheapPasta;
    }
    else if (i == PastaType::RegularPasta) {
        newPasta = new RegularPasta;
    }
    else if (i == PastaType::PremiumPasta) {
        newPasta = new PremiumPasta;
    }
    return newPasta;
}

void CheckAllPasta(Iterator<Pasta*>* it)
{
    for (it->First(); !it->IsDone(); it->Next())
    {
        Pasta* currentPasta = it->GetCurrent();
        currentPasta->checkQuality();
    }
}

class PastaColorDecorator : public IteratorDecorator<class Pasta*>
{
private:
    PastaColor TargetColor;
public:
    PastaColorDecorator(Iterator<Pasta*>* it, PastaColor color)
        : IteratorDecorator<Pasta*>(it), TargetColor(color) {}

    void First()
    {
        this->It->First();
        while (!this->It->IsDone() && It->GetCurrent()->GetColor() != TargetColor)
        {
            this->It->Next();
        }
    }

    void Next()
    {
        do
        {
            this->It->Next();
        } while (!this->It->IsDone() && It->GetCurrent()->GetColor() != TargetColor);
    }
};

class PastaQualityDecorator : public IteratorDecorator<class Pasta*>
{
private:
    bool TargetPremium;
public:
    PastaQualityDecorator(Iterator<Pasta*>* it, bool premium) : IteratorDecorator<Pasta*>(it), TargetPremium(premium) {}

    void First()
    {
        this->It->First();
        while (!this->It->IsDone() && this->It->GetCurrent()->isPremium() != TargetPremium)
        {
            this->It->Next();
        }
    }

    void Next()
    {
        do
        {
            this->It->Next();
        } while (!this->It->IsDone() && this->It->GetCurrent()->isPremium() != TargetPremium);
    }
};

int main() {
    setlocale(LC_ALL, "ru_RU");
    cout << "===== Лабораторная работа №4 (Паста) =====" << endl;
    cout << "Демонстрация паттернов Итератор, Декоратор, Адаптер" << endl << endl;

    cout << "What type of pasta do you want? (1 - Premium, 2 - Regular, 3 - Cheap)" << endl;

    PastaType type = PastaType::Undefined;
    int ii;
    cin >> ii;
    type = static_cast<PastaType>(ii);

    cout << "Creating a single pasta object..." << endl;
    Pasta* newPasta = createPasta(type);
    delete newPasta;

    Pasta* newPasta2 = createPasta(type);
    cout << "Pasta object created (but not used further)." << endl << endl;

    size_t N = 0;
    cout << "Enter quantity of pasta packages to create: ";
    cin >> N;

    cout << endl;
    cout << "--- Stack of PremiumPasta objects (by value) ---" << endl;
    StackClass<PremiumPasta> premiumStack;
    for (size_t i = 0; i < N; i++)
    {
        PremiumPasta newPremiumPasta;
        premiumStack.Push(newPremiumPasta);
    }
    cout << "Premium pasta stack size: " << premiumStack.Size() << endl << endl;

    cout << "--- Stack of Pasta* pointers (random types) ---" << endl;
    StackClass<Pasta*> PastaStack;
    for (size_t i = 0; i < N; i++)
    {
        int pasta_num = rand() % 3 + 1;
        PastaType pasta_type = static_cast<PastaType>(pasta_num);
        Pasta* newPasta = createPasta(pasta_type);
        PastaStack.Push(newPasta);
    }
    cout << "Pasta stack size: " << PastaStack.Size() << endl << endl;

    cout << "--- Array of Pasta* pointers (random types) ---" << endl;
    Array<Pasta*> PastaArray;
    for (size_t i = 0; i < N; i++)
    {
        int pasta_num = rand() % 3 + 1;
        PastaType pasta_type = static_cast<PastaType>(pasta_num);
        Pasta* newPasta = createPasta(pasta_type);
        PastaArray.Add(newPasta);
    }
    cout << "Pasta array size: " << PastaArray.Size() << endl << endl;

    cout << "--- List of Pasta* pointers (STL list, random types) ---" << endl;
    list<Pasta*> PastaList;
    for (size_t i = 0; i < N; i++)
    {
        int pasta_num = rand() % 3 + 1;
        PastaType pasta_type = static_cast<PastaType>(pasta_num);
        Pasta* newPasta = createPasta(pasta_type);
        PastaList.push_back(newPasta);
    }
    cout << "Pasta list size: " << PastaList.size() << endl << endl;

    // Демонстрация работы итераторов и декораторов
    cout << " Демонстрация итераторов и декораторов " << endl;

    cout << endl << "1. Проверка качества ВСЕЙ пасты в массиве (без фильтра):" << endl;
    Iterator<Pasta*>* allIt = PastaArray.GetIterator();
    CheckAllPasta(allIt);
    delete allIt;

    cout << endl << "2. Проверка только ПРЕМИУМ пасты (декоратор PastaQualityDecorator):" << endl;
    Iterator<Pasta*>* premiumIt = new PastaQualityDecorator(PastaArray.GetIterator(), true);
    CheckAllPasta(premiumIt);
    delete premiumIt;

    cout << endl << "3. Проверка только БЕЛОЙ пасты (декоратор PastaColorDecorator):" << endl;
    Iterator<Pasta*>* whiteIt = new PastaColorDecorator(PastaArray.GetIterator(), PastaColor::White);
    CheckAllPasta(whiteIt);
    delete whiteIt;

    cout << endl << "4. Проверка БЕЛОЙ ПРЕМИУМ пасты (комбинация двух декораторов):" << endl;
    Iterator<Pasta*>* premiumWhiteIt =
        new PastaQualityDecorator(new PastaColorDecorator(PastaArray.GetIterator(), PastaColor::White), true);
    CheckAllPasta(premiumWhiteIt);
    delete premiumWhiteIt;

    cout << endl << "5. Проверка БЕЛОЙ ПРЕМИУМ пасты с использованием АДАПТЕРА для STL list:" << endl;
    Iterator<Pasta*>* adaptedIt = new ConstIteratorAdapter<std::list<Pasta*>, Pasta*>(&PastaList);
    Iterator<Pasta*>* adaptedWhiteIt = new PastaQualityDecorator(new PastaColorDecorator(adaptedIt, PastaColor::White), true);
    CheckAllPasta(adaptedWhiteIt);
    delete adaptedWhiteIt;

    return 0;
}
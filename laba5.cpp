#include<iostream>
#include <stdio.h>
#include <stdlib.h>
#include "pattern.h"
#include <vector>
#include <list>
#include <cstdlib>
#include <ctime>

using namespace std;

enum class PastaColor : int
{
    White,
    Blue,
    Red,
    Green
};

enum class TargetConsumer : int
{
    Kids,
    Chefs,
    Gourmets,
    HealthConscious,
    None
};

class TargetStrategy {
public:
    virtual ~TargetStrategy() {}
    virtual void target() = 0;
};

class KidsTargetStrategy : public TargetStrategy
{
    void target() { cout << "Fun shapes for kids!"; }
};

class ChefsTargetStrategy : public TargetStrategy
{
    void target() { cout << "Perfect for professional cooking"; }
};

class GourmetsTargetStrategy : public TargetStrategy
{
    void target() { cout << "Artisanal quality for discerning tastes"; }
};

class HealthTargetStrategy : public TargetStrategy
{
    void target() { cout << "Organic and healthy ingredients"; }
};

TargetStrategy* CreateTargetStrategy(TargetConsumer targetGroup)
{
    switch (targetGroup)
    {
    case TargetConsumer::Kids: return new KidsTargetStrategy;
    case TargetConsumer::Chefs: return new ChefsTargetStrategy;
    case TargetConsumer::Gourmets: return new GourmetsTargetStrategy;
    case TargetConsumer::HealthConscious: return new HealthTargetStrategy;
    default: return nullptr;
    }
}

class Pasta {
private:
    int cookingTime;
    PastaColor color;
    TargetStrategy* targetGroup;

    void DoTargetUsingStrategy()
    {
        if (targetGroup == nullptr)
        {
            cout << "Not for sale!";
            return;
        }
        else
        {
            targetGroup->target();
        }
    }

    void CheckQuality()
    {
        if (isPremium())
        {
            cout << "Premium quality!";
        }
        else
        {
            cout << "Standard quality";
        }
    }

protected:
    bool premium;
public:
    PastaColor GetColor() const { return color; }
    int GetCookingTime() const { return cookingTime; }
    virtual void printType() = 0;
    virtual void Package() = 0;

    Pasta(PastaColor color) : cookingTime(12), color(color), thickness(2), targetGroup(nullptr)
    {
        premium = static_cast<bool>(rand() % 2);
    }

    ~Pasta()
    {
        if (targetGroup != nullptr) delete targetGroup;
    };

public:
    int thickness;
    bool isPremium() const { return premium; }

    virtual void description()
    {
        if (isPremium())
        {
            cout << "This is high-quality pasta";
        }
        else
        {
            cout << "This is regular pasta";
        }
    }

    void target()
    {
        printType();
        cout << ":";
        CheckQuality();
        cout << ":";
        description();
        cout << " : ";
        DoTargetUsingStrategy();
        cout << "\n";
    }

    void SetTargetGroup(TargetStrategy* target)
    {
        targetGroup = target;
    };
};

class CheapPasta : public Pasta
{
protected:
    int weight;
public:
    CheapPasta() : Pasta(PastaColor::Blue) { SetTargetGroup(CreateTargetStrategy(TargetConsumer::Kids)); }
    ~CheapPasta() {}

    void printType() { cout << "Cheap pasta"; }
    void Package() { cout << "Simple plastic package"; }
};

class RegularPasta : public Pasta
{
protected:
    bool eggAdded;
public:
    RegularPasta() : Pasta(PastaColor::White) { SetTargetGroup(CreateTargetStrategy(TargetConsumer::Chefs)); }
    ~RegularPasta() {}

    void printType() { cout << "Regular pasta"; }
    void Package() { cout << "Cardboard box"; }
};

class PremiumPasta : public Pasta
{
public:
    PremiumPasta() : Pasta(PastaColor::Red) { SetTargetGroup(CreateTargetStrategy(TargetConsumer::Gourmets)); }
    ~PremiumPasta() {}
    void printType() { cout << "Premium pasta"; }
    void Package() { cout << "Luxury package"; }
};

enum class PastaType : int
{
    PremiumPasta = 1,
    RegularPasta = 2,
    CheapPasta = 3,
    Undefined = 0
};

Pasta* CreatePasta(PastaType type)
{
    Pasta* newPasta = nullptr;

    if (type == PastaType::CheapPasta)
    {
        newPasta = new CheapPasta;
    }
    else if (type == PastaType::RegularPasta)
    {
        newPasta = new RegularPasta;
    }
    else if (type == PastaType::PremiumPasta)
    {
        newPasta = new PremiumPasta;
    }
    return newPasta;
}

void DescribeAll(Iterator<Pasta*>* it)
{
    for (it->First(); !it->IsDone(); it->Next())
    {
        Pasta* currentPasta = it->GetCurrent();
        currentPasta->description();
    }
}

void TargetAll(Iterator<Pasta*>* it)
{
    for (it->First(); !it->IsDone(); it->Next())
    {
        Pasta* currentPasta = it->GetCurrent();
        currentPasta->target();
    }
}

void TargetAllPremium(Iterator<Pasta*>* it)
{
    for (it->First(); !it->IsDone(); it->Next())
    {
        Pasta* currentPasta = it->GetCurrent();
        if (!currentPasta->isPremium()) continue;
        currentPasta->target();
    }
}

void TargetAllWhite(Iterator<Pasta*>* it)
{
    for (it->First(); !it->IsDone(); it->Next())
    {
        Pasta* currentPasta = it->GetCurrent();
        if (currentPasta->GetColor() != PastaColor::White) continue;
        currentPasta->target();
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

class PastaPremiumDecorator : public IteratorDecorator<class Pasta*>
{
private:
    bool TargetPremium;
public:
    PastaPremiumDecorator(Iterator<Pasta*>* it, bool premium)
        : IteratorDecorator<Pasta*>(it), TargetPremium(premium) {}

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

int main()
{
    srand(time(nullptr));
    int N = 5;

    StackClass<Pasta*> PastaStack;

    for (size_t i = 0; i < N; i++)
    {
        int pasta_num = rand() % 3 + 1;
        PastaType pasta_type = static_cast<PastaType>(pasta_num);
        Pasta* newPasta = CreatePasta(pasta_type);
        PastaStack.Push(newPasta);
    }

    cout << "Pasta stack size: " << PastaStack.Size() << endl;

    Iterator<Pasta*>* it2 = PastaStack.GetIterator();
    cout << endl;

    Array<Pasta*> PastaArray;
    for (size_t i = 0; i < N; i++)
    {
        int pasta_num = rand() % 3 + 1;
        PastaType pasta_type = static_cast<PastaType>(pasta_num);
        Pasta* newPasta = CreatePasta(pasta_type);
        PastaArray.Add(newPasta);
    }

    cout << "size array pasta: " << PastaStack.Size() << endl;
    cout << "" << endl;

    list<Pasta*> PastaList;
    for (size_t i = 0; i < N; i++)
    {
        int pasta_num = rand() % 3 + 1;
        PastaType pasta_type = static_cast<PastaType>(pasta_num);
        Pasta* newPasta = CreatePasta(pasta_type);
        PastaList.push_back(newPasta);
    }

    cout << "Stack class";
    cout << endl << "size stack: " << PastaStack.Size() << endl;
    Iterator<Pasta*>* it7 = PastaStack.GetIterator();
    TargetAll(it7);

    cout << endl << "Red Premium pasta:" << endl;
    Iterator<Pasta*>* PremiumRedIt = new PastaPremiumDecorator(new PastaColorDecorator(PastaStack.GetIterator(), PastaColor::Red), true);
    TargetAll(PremiumRedIt);
    delete PremiumRedIt;

    cout << "Array class" << endl;
    cout << endl << "Premium pasta only:" << endl;
    Iterator<Pasta*>* PremiumIt = new PastaPremiumDecorator(PastaArray.GetIterator(), true);
    TargetAll(PremiumIt);
    delete PremiumIt;

    cout << endl << "White pasta:" << endl;
    Iterator<Pasta*>* WhiteIt = new PastaColorDecorator(PastaArray.GetIterator(), PastaColor::White);
    TargetAll(WhiteIt);
    delete WhiteIt;

    cout << endl << "White premium pasta:" << endl;
    Iterator<Pasta*>* PremiumWhiteIt =
        new PastaPremiumDecorator(new PastaColorDecorator(PastaArray.GetIterator(), PastaColor::White), true);
    TargetAll(PremiumWhiteIt);
    delete PremiumWhiteIt;

    cout << endl << "White premium pasta using adapted iterator (another container):" << endl;
    Iterator<Pasta*>* adaptedIt = new ConstIteratorAdapter<std::list<Pasta*>, Pasta*>(&PastaList);
    Iterator<Pasta*>* adaptedWhiteIt = new PastaPremiumDecorator(new PastaColorDecorator(adaptedIt, PastaColor::White), true);
    TargetAll(adaptedWhiteIt);
    delete adaptedWhiteIt;

    cout << "STL:" << endl;
    vector<Pasta*> stlVector;
    for (int i = 0; i < 5; ++i) {
        int pasta_num = rand() % 3 + 1;
        PastaType pasta_type = static_cast<PastaType>(pasta_num);
        Pasta* newPasta = CreatePasta(pasta_type);
        stlVector.push_back(newPasta);
    }

    Iterator<Pasta*>* stlIt = new ConstIteratorAdapter<vector<Pasta*>, Pasta*>(&stlVector);
    TargetAll(stlIt);
    delete stlIt;

    return 0;
}

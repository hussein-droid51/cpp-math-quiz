using namespace std;

#include <iostream>
#include <cstdlib>   
#include <ctime>

enum enOpertionLevel { Easey = 1, med = 2, Hard = 3 ,mix=4 };
enum enOpertionType { add = 1, sub = 2, mul = 3,Div=4,Mix=5 };
struct stQuestion
{
    int Number1 = 0;
    int Number2 = 0;
    enOpertionLevel opertionLevel;
    enOpertionType opertionType;
    short CorrectAnswer = 0;
    int playerAnswer = 0;
    bool AnswerResult=false;
};

struct stQuiezz {
    stQuestion QuestionList[100];
    short NumberOfQuestions;
    short QuestionLevel;
    enOpertionLevel opertionLevel;
    enOpertionType opertionType;
    short NumberOfRightAnswer=0;
    short NumberOfWrongAnswer=0;
    bool isPass = false;
   
};

int RandomNumber(int From, int To)
{
    return rand() % (To - From + 1) + From;

}
short ReadHowmanyQuestion()
{
    short HowmanyQuestion ;
    do
    {
        cout << "How many Question do you want to Answer ? ";
        cin >> HowmanyQuestion;
    } while (HowmanyQuestion < 1 || HowmanyQuestion>10);

    return HowmanyQuestion;
}

enOpertionLevel ReadQuestionLevel()
{
    short QuestionLevel ;

    do{
        cout << "Enter Question Level [1]Easey,[2]med,[3]Hard,[4]Mix ? \n";
        cin >> QuestionLevel;
    } while (QuestionLevel < 1 || QuestionLevel>10);
    
        return (enOpertionLevel)QuestionLevel;


}

int AskingAnswer()
{
    int AskingAnswer ;
   cin>> AskingAnswer;
   return AskingAnswer;
}
enOpertionType ReadQuestionType()
{
    short TypeLvel ;
    do{
        cout << "Enter Opertion Type [1]Add,[2]Sub,[3]Mul,[4]Div,[5]Mix ? \n";
        cin >> TypeLvel;
    } while (TypeLvel < 1 || TypeLvel>10);
     return (enOpertionType)TypeLvel;
    
}

enOpertionType GetRandomOperationType()
{
    int OP = RandomNumber(1, 4);
    return (enOpertionType)OP;
}

int SimpleCalculator(int Number1, int Number2, enOpertionType OpType)
{
    switch (OpType)
    {
    case enOpertionType::add:
        return  Number1 + Number2;
    case enOpertionType::sub:
        return Number1 - Number2;
    case enOpertionType::mul:
        return Number1 * Number2;
    case enOpertionType::Div:
        return (Number2 != 0) ? (Number1/Number2):0;
    default:
        return Number1 + Number2;

    }
}

stQuestion GenreatQuestion(enOpertionLevel QuestionLevel,enOpertionType QuestionType)
{
    stQuestion Question;
    if (QuestionLevel==enOpertionLevel::mix)
    {
        QuestionLevel = (enOpertionLevel)RandomNumber(1, 3);
    }
    if (QuestionType == enOpertionType::Mix)
    {
        QuestionType = GetRandomOperationType() ;
    }

    Question.opertionType = QuestionType;  

    switch (QuestionLevel)
    {
    case enOpertionLevel::Easey:
        Question.Number1 = RandomNumber(1, 10);
        Question.Number2 = RandomNumber(1, 10);
        break;
        

    case enOpertionLevel::med:
        Question.Number1 = RandomNumber(10, 50);
        Question.Number2 = RandomNumber(10, 50);
        break;

    case enOpertionLevel::Hard:
        Question.Number1 = RandomNumber(50, 100);
        Question.Number2 = RandomNumber(50, 100);

        break;
       
    default:
        Question.Number1 = RandomNumber(1, 10);
        Question.Number2 = RandomNumber(1, 10);
        break;
    }
    Question.CorrectAnswer = SimpleCalculator(Question.Number1, Question.Number2, Question.opertionType);
    Question.opertionLevel = QuestionLevel;
 

    return Question;
}

void GenreatQuizzQuestions(stQuiezz& Quiezz)
{
    for (short Question = 0; Question < Quiezz.NumberOfQuestions; Question++)
    {
        Quiezz.QuestionList[Question] = GenreatQuestion(Quiezz.opertionLevel,Quiezz.opertionType);
    }
}

string GetOpTypeSymbell(enOpertionType OpType)
{
    switch (OpType)
    {
      case enOpertionType::add:
        return "+";
      case enOpertionType::sub:
          return "-";
      case enOpertionType::Div:
          return "/";
      case enOpertionType::mul:
          return "*";
      default:
          return"mix";

    }
} 

void PrintTheQuestion(stQuiezz& Quizz,short QuestionNumber)
{
    cout << "\n";
    cout << "Question[" << QuestionNumber + 1 << "/" << Quizz.NumberOfQuestions << "]\n\n";
    cout << Quizz.QuestionList[QuestionNumber].Number1 << endl;
    cout << Quizz.QuestionList[QuestionNumber].Number2 << " ";
    cout << GetOpTypeSymbell(Quizz.QuestionList[QuestionNumber].opertionType);
    cout << "\n----------------" << endl;
}

void setScreencolor(bool Right)
{
    if (Right)
    {
        system("color F2");
    }
    else
    {
        system("color 4F");
        cout << "\a";
    }
}

void  correctTheQuestionAnswer(stQuiezz&Quizz,short QuestionNumber)

{
    if (Quizz.QuestionList[QuestionNumber].playerAnswer != Quizz.QuestionList[QuestionNumber].CorrectAnswer)
    {
        Quizz.QuestionList[QuestionNumber].AnswerResult=false ;
            Quizz.NumberOfWrongAnswer++;
            cout << "Wrong Answer :-( \n";
            cout << "The Right Answer is " <<
                Quizz.QuestionList[QuestionNumber].CorrectAnswer;
            cout << endl;
    }
    else
    {
        Quizz.QuestionList[QuestionNumber].AnswerResult = true;
        Quizz.NumberOfRightAnswer++;
        cout << "Right Answer :-) \n";
    }
    cout << endl;
    
    setScreencolor(Quizz.QuestionList[QuestionNumber].AnswerResult);
}

void AskAndCorrectQuestionListAnswer(stQuiezz& Quizz)
{
    for (short QuestionNumber = 0; QuestionNumber < Quizz.NumberOfQuestions; QuestionNumber++)
    {
        PrintTheQuestion(Quizz, QuestionNumber);
        Quizz.QuestionList[QuestionNumber].playerAnswer = AskingAnswer();
        correctTheQuestionAnswer(Quizz,QuestionNumber);
    }
    Quizz.isPass = (Quizz.NumberOfRightAnswer >= Quizz.NumberOfWrongAnswer);
}

string GetFinalResultTest(bool pass)
{
    if (pass)
        return "Pass :-) ";
    else
        return "Fail :-( "; 
}


string GetQuestionLevelText(enOpertionLevel QuestionLevel)
{
    string arrQuestionLevelText[4] = { "Easy","med","Hard","Mix" };
    return arrQuestionLevelText[QuestionLevel - 1];
}

void PrintQuizzResult(stQuiezz Quiezz)
{
    cout << "\n";
    cout << "_____________________________\n\n";
    cout << "Final Result is" << GetFinalResultTest(Quiezz.isPass);
    cout << "\n-------------------------\n\n";
    cout << "Number Of Question  :" << Quiezz.NumberOfQuestions << endl;
    cout << "Question Level      : " << GetQuestionLevelText(Quiezz.opertionLevel) << endl;
    cout << "Op Type             : " << GetOpTypeSymbell(Quiezz.opertionType) << endl;
    cout << "Right Answer        : " << Quiezz.NumberOfRightAnswer << endl;
    cout << "Wrong Answer         : " << Quiezz.NumberOfWrongAnswer << endl;
    cout << "---------------------------" << endl;

}



void playMathGame()
{
    stQuiezz Quiezz;
    
    Quiezz.NumberOfQuestions = ReadHowmanyQuestion();
    Quiezz.QuestionLevel= ReadQuestionLevel();
    Quiezz.opertionType= ReadQuestionType();
    GenreatQuizzQuestions(Quiezz);
    AskAndCorrectQuestionListAnswer(Quiezz);
    PrintQuizzResult(Quiezz);
    
    

}

void RestScreen()
{
    system("cls");
    system("color 0F");
}
void startGame()
{
    char PlayAgain = 'Y';
    do{
        RestScreen();
        playMathGame();
        cout << endl<<"Do you want to play Again ? Y/N";
        cin >> PlayAgain;
    } while (PlayAgain == 'Y' || PlayAgain == 'y');
}

int main()
{
    srand((unsigned)time(NULL));
    startGame();
}



#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

enum enexamlevel {easy=1,mideam=2,hard=3,mix=4};
enum enexamtyep {add=1,subtract=2,multi=3,divide=4,Mix=5};

string getoptypeSymbol(enexamtyep optype){
    switch(optype)
    {
   case   enexamtyep::add:return "+";
   case   enexamtyep::subtract:return "-";
   case   enexamtyep::multi:return "*";
   case   enexamtyep::divide:return "/";
      default:return "Mix";
 }

}

string getquestionleveltext(enexamlevel qulevel){
    string arrQuestionleveltext[4] = { "Easy", "Med", "Hard", "Mix" };
    return arrQuestionleveltext[qulevel-1];
}

int randomnumber(int from, int to){

int randnumber = rand() % (to-from+1)+from;
return randnumber; }

 void  setscreencolor(bool Right){

     if(Right)
     {system("color 2F");}


   else{  system("color 4F");

        cout << "\a";}

     }


 short howmanyquestions(){
  short numberofquestions=0;
  do{  cout << "How many question you want to answer(1 to 10)?";
       cin >> numberofquestions;
       cout << "\n\n";
    }while(numberofquestions<0||numberofquestions>10);

    return numberofquestions;
 }

 enexamlevel readquestionlevel(){
     short Questionlevel=0;
     do{
        cout << "Enter Question level: [1]Easy,[2]Med,[3]Hard,[4]Mix ?";
        cin >> Questionlevel;
        cout << "\n\n";
     }while(Questionlevel<0||Questionlevel>4);
     return (enexamlevel)Questionlevel;
 }

 enexamtyep readoptype(){

     short optype=0;
     do {cout << "Enter Opretion Type: [1]Add,[2]Sub,[3]mul,[4]Div,[5]Mix ? ";
         cin >> optype;
        }while(optype<0||optype>5);

        return (enexamtyep)optype;
 }

 struct stquestion{
     int number1=0;
     int number2=0;
     enexamlevel questionlevel;
     enexamtyep questiontype;
     int corrcetanswer=0;
     int playeranswer=0;
     bool answerresult=false;
 };

 struct stquizz {

  stquestion questionlist[100];
  short numberofquestion=0;
  enexamlevel questionlevel;
  enexamtyep questiontype;
  short numberofWronganswer=0;
  short numberofRightanswer=0;
  bool  isPass=false;
 };

 int simpalcalculator(int number1,int number2,enexamtyep Optype){

  switch (Optype){
case enexamtyep::add:return number1+number2;break;
case enexamtyep::subtract:return number1-number2;break;
case enexamtyep::multi:return number1*number2;break;
case enexamtyep::divide:return number1/number2;break;
default:return number1+number2;}
 }

 enexamtyep getrandomopertiontype(){

int Op = randomnumber(1,4);
return (enexamtyep)Op;
 }

 stquestion generatquestion(enexamlevel questionlevel,enexamtyep Optype){

     stquestion question;
     if(questionlevel==enexamlevel::mix){questionlevel= (enexamlevel)randomnumber(1,3); }
     if(Optype==enexamtyep::Mix){Optype = getrandomopertiontype(); }

     question.questiontype = Optype;

     switch(questionlevel)
     {
   case enexamlevel::easy:
    question.number1 = randomnumber(1,10);
    question.number2 = randomnumber(1,10);

    question.corrcetanswer = simpalcalculator(question.number1,question.number2,question.questiontype);
    question.questionlevel = questionlevel;
    return question;

    case enexamlevel::mideam:
    question.number1 = randomnumber(10,50);
    question.number2 = randomnumber(10,50);

    question.corrcetanswer = simpalcalculator(question.number1,question.number2,question.questiontype);
    question.questionlevel = questionlevel;
    return question;

    case enexamlevel::hard:
    question.number1 = randomnumber(50,100);
    question.number2 = randomnumber(50,100);

    question.corrcetanswer = simpalcalculator(question.number1,question.number2,question.questiontype);
    question.questionlevel = questionlevel;
    return question;
     }
     return question;
 }

 void generatquizzquestion(stquizz &quizz){
     for (short question;question<quizz.numberofquestion;question++)

    {quizz.questionlist[question]= generatquestion(quizz.questionlevel,quizz.questiontype); }
 }

int readquestionanswer(){
    int answer = 0;
    cin >> answer;
    return answer;
}

void printthequestion (stquizz &quizz,short questionnumber){
    cout << "\n Question [" << questionnumber+1 << "/" << quizz.numberofquestion << "] \n\n";
    cout << quizz.questionlist[questionnumber].number1 << endl;
    cout << quizz.questionlist[questionnumber].number2 << " " ;
    cout << getoptypeSymbol(quizz.questionlist[questionnumber].questiontype);
    cout << "_________\n" << endl;
}

void correctthequestionanswer(stquizz &quizz,short questionnumber){
    if (quizz.questionlist[questionnumber].playeranswer!=quizz.questionlist[questionnumber].corrcetanswer)
    {
        quizz.questionlist[questionnumber].answerresult=false;
        quizz.numberofWronganswer++;

        cout << "Wrong answer :-(\n ";
        cout << "The Right answer is: ";
        cout << quizz.questionlist[questionnumber].corrcetanswer <<"\n";
    }
    else
    {
       quizz.questionlist[questionnumber].answerresult=true;
       quizz.numberofRightanswer++;

       cout << "Right answer :-)\n";
    }
    cout << endl;
    setscreencolor(quizz.questionlist[questionnumber].answerresult);
}

void askandcorrectthequestionlistanswers(stquizz &quizz){
    for (short questionnumber=0;questionnumber<quizz.numberofquestion;questionnumber++){
        printthequestion(quizz,questionnumber);
        quizz.questionlist[questionnumber].playeranswer = readquestionanswer();
        correctthequestionanswer(quizz,questionnumber);
    }

    quizz.isPass = (quizz.numberofRightanswer>=quizz.numberofWronganswer);
}


string getfinalresulttext(bool Pass){
if (Pass) return "Pass :-)";
else return "Fail :-("; }

void printquizzresult(stquizz quizz){
    cout << "\n________________________\n\n";
    cout << "Final Result is :" << getfinalresulttext(quizz.isPass);
    cout << "\n_________________________\n\n";

    cout << "Number of Questions: " << quizz.numberofquestion << endl;
    cout << "Queshtion level    : "  << getfinalresulttext(quizz.questionlevel) << endl;
    cout << "OPtype             : " << getoptypeSymbol(quizz.questiontype) << endl;
    cout << "Number oF TheWrong Answer: " << quizz.numberofWronganswer << endl;
    cout << "Number oF TheRight Answer: " << quizz.numberofRightanswer << endl;
    cout << "____________________________\n";}

void playgame(){
   stquizz quizz;
   quizz.numberofquestion = howmanyquestions();
   quizz.questionlevel = readquestionlevel();
   quizz.questiontype = readoptype();

   generatquizzquestion(quizz);
   askandcorrectthequestionlistanswers(quizz);

   printquizzresult(quizz);
}

void resetscreen(){
    system("cls");
    system("color 0F");
}

void startthegame(){

 char playagain='Y';

 do { resetscreen();

    playgame();

 cout << "\t\t\ndo you want to play again? (Y/N): ";
 cin >> playagain;

  } while(playagain=='Y'||playagain=='y'); }


int main(){

srand((unsigned)time(NULL));

startthegame(); }

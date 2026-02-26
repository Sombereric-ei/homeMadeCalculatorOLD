#include <stdio.h>
#include <string.h>
#include <math.h>
#pragma warning(disable: 4996) // required by Visual Studio

//to inverse negative exponents
int const inverse = 1;
//the number pi
double const pi = 3.1415926535;
//eulers number
double const e = 2.7182818284;
// to step variables by two in certain functions
int const step = 2;
//used to half numbers within formulas
double const formulahalf = 0.5;

//prototypes
//not original functions
//provided by professor
double getNum(void);

//selfcreated functions
double powerto(double, double);
double factorial(double);
double cosine(double);
double sine(double);
double tangant(double);
double rootof(double, double);
double percentage(double, double);
double modulus(double, double);
double naturallogarithm(double);

int main(void)
{
	//used to determin operation
	char mathoperator;

	printf("please input first number\n");
	double firstnum = getNum();

	//list of current operations the caluclator can do
	printf("choose math operatoration\n");
	printf("+(addition) , -(subtraction) , x(multiplication) , /(division)\n");
	printf("trigonomatry in degrees\n");
	printf("s(sine), c(cosine), t(tangent)\n");
	printf("r(root), %%(Percentage), m(modulus)\n");
	printf("^(powerto), !(factorial)\n");

	//scans user input to determine math operation
	scanf(" %c", &mathoperator);

	//stops scanf from breaking program
	getchar();

	//for mathmatical operations that dont require second number
	//will not ask for second number
	if (mathoperator == '!')
	{
		double fact = factorial(firstnum);
		printf("%f", fact);
	}
	else if (mathoperator == 'c')
	{
		double cos = cosine(firstnum);
		printf("%.6f", cos);
	}
	else if (mathoperator == 's')
	{
		double sin = sine(firstnum);
		printf("%.6f", sin);
	}
	else if (mathoperator == 't')
	{
		double tan = tangant(firstnum);
		printf("%.6f", tan);
	}
	else if (mathoperator == 'n')
	{
		double ln = naturallogarithm(firstnum);
		printf("%.6f", ln);
	}
	else
	{
		//for math operations that require a second number
		//will ask for second number
		printf("please input second number\n");
		double secondnum = getNum();

		//basic math operations
		if (mathoperator == '-')
		{
			double sub = firstnum - secondnum;
			printf("the result is %f", sub);
		}
		else if (mathoperator == '+')
		{
			double add = firstnum + secondnum;
			printf("the result is %f", add);
		}
		//can accept both ways of writing multiplication
		else if (mathoperator == 'x' || mathoperator == '*')
		{
			double multiply = firstnum * secondnum;
			printf("the result is %f", multiply);
		}
		//first number to the power of the second number
		else if (mathoperator == '^')
		{
			double exponet = powerto(firstnum, secondnum);
			printf("%f", exponet);
		}
		// firstnumber percent of the second number
		else if (mathoperator == '%')
		{
			double percent = percentage(firstnum, secondnum);
			printf("%f", percent);
		}
		//remainder of the first number divided by the second number
		//if division by zero prints 'nan'
		else if (mathoperator == 'm')
		{
			double mod = modulus(firstnum, secondnum);
			printf("%f", mod);
		}
		else if (mathoperator == 'r')
		{
			double root = rootof(firstnum, secondnum);
			printf("%.6f", root);
		}
		else
		{
			//divison with check for division by zero
			if (secondnum == 0)
			{
				//division by zero is undefined
				printf("undefined");
			}
			else
			{
				double divide = firstnum / secondnum;
				printf("the result is %.6f", divide);
			}
		}
	}
	return 0;
}

//
// FUNCTION : powerto
// DESCRIPTION :
// firstnum to the power of secondnum and provides a double value
// PARAMETERS :
// firstnum: provided by user input
// secondnum: provied by user input
// RETURNS :
// double: firstnum with new value
// -1.00 on error
//
double powerto(double firstnum, double secondnum)
{
	//positive exponents
	if (secondnum > 0)
	{
		//uses thirdnum to allow firstnum to multiple to itself
		double thirdnum = firstnum;
		while (secondnum > 1)
		{
			//secondnum used as counter 
			//to determine how many mulitplication actions
			secondnum = --secondnum;
			firstnum = firstnum * thirdnum;
		}
	}
	//negative exponents
	else if (secondnum < 0)
	{
		//uses thirdnum to allow firstnum to multiple to itself
		double thirdnum = firstnum;
		while (secondnum < -1)
		{
			//secondnum used as counter 
			//to determine how many mulitplication actions
			secondnum = ++secondnum;
			firstnum = firstnum * thirdnum;
		}
		//negative exponets turn numbers to inverse
		//turns the number into its inverse
		firstnum = inverse / firstnum;
	}
	//exponents that equal zero
	else
	{
		//all numbers to the power of zero are equal to one
		//sets it to inverse as its a constant
		firstnum = inverse;
	}
	return firstnum;
}

//
// FUNCTION : factorial
// DESCRIPTION :
// does the factorial of the first number
// PARAMETERS :
// firstnum: provided by user input
// RETURNS :
// double: firstnum with new value
// -1.00 on error
//
double factorial(double firstnum)
{
	if (firstnum != 0)
	{
		//sets counter to the number the user wishes to use
		int counter = firstnum;
		while (counter > 1)
		{
			//multiplies the counter to the number until counter reaches 1
			counter = --counter;
			firstnum = firstnum * counter;
		}
	}
	else
	{
		//factorial of zero is one.
		firstnum = inverse;
	}
	return firstnum;
}

//
// FUNCTION : cosine
// DESCRIPTION :
// finds the cosine of a input number
// PARAMETERS :
// firstnum: provided by user input
// RETURNS :
// double: answerc (the cos of the input number in degrees)
// -1.00 on error
//
double cosine(double firstnum)
{
	//cosine using maclaurin series expansion
	// variabel to go from degrees to radians
	// needs a remake(so that is similar to sine)
	int degree = 180;
	//starting number within formla
	int fact = 2;
	//converts firstnum from degrees into radians
	double radians = firstnum * (pi / degree);
	//final answer
	double answerS = inverse;
	//used to rotate addition and subtraction
	int count = 1;
	//while statement is to determine how many steps
	//more or less can be addede depedning on desired acuracey
	//must be incremented by 2 starting at number 1
	while (fact < 10)
	{
		//if else statement to rotate wether its going to add or sutract
		if (count % 2 == 0)
		{
			answerS = answerS + ((powerto(radians, fact) / factorial(fact)));
			//steps up fact to follow (insert guys name here)formula
			fact = fact + step;
			//changes count number to all rotation of if else statement
			count = ++count;
		}
		else
		{
			answerS = answerS - ((powerto(radians, fact) / factorial(fact)));
			//steps up fact to follow (insert guys name here)formula
			fact = fact + step;
			//changes count number to all rotation of if else statement
			count = ++count;
		}
	}
	return answerS;
}

//
// FUNCTION : sine
// DESCRIPTION :
// finds the sine of a input number
// PARAMETERS :
// firstnum: provided by user input
// RETURNS :
// double: answerc (the sin of the input number in degrees)
// -1.00 on error
//
double sine(double firstnum)
{
	//sine using maclaurin series expansion
	//variabel to go from degrees to radians
	int degree = 180;
	//starting number within formla
	int fact = 3;
	//converts firstnum from degrees into radians
	double radians = firstnum * (pi / degree);
	//final answer
	double answerS = radians;
	//used to rotate addition and subtraction
	int count = 1;
	//while statement is to determine how many steps
	//more or less can be addede depedning on desired acuracey
	//must be incremented by 2 starting at number 1
	while (fact < 11)
	{
		//if else statement to rotate wether its going to add or sutract
		if (count % 2 == 0)
		{
			answerS = answerS + ((powerto(radians, fact) / factorial(fact)));
			//steps up fact to follow (insert guys name here)formula
			fact = fact + step;
			//changes count number to all rotation of if else statement
			count = ++count;
		}
		else
		{
			answerS = answerS - ((powerto(radians, fact) / factorial(fact)));
			//steps up fact to follow (insert guys name here)formula
			fact = fact + step;
			//changes count number to all rotation of if else statement
			count = ++count;
		}
	}
	return answerS;
}

//
// FUNCTION : tangant
// DESCRIPTION :
// finds the tan of the input number
// PARAMETERS :
// firstnum: provided by user input
// RETURNS :
// double: answerc (the tangant of the input number in degrees)
// -1.00 on error
//
double tangant(double firstnum)
{
	//tangant is as simple as dividing sine over cosine functions
	double answert = sine(firstnum) / cosine(firstnum);
	return answert;
}

//
// FUNCTION : rootof
// DESCRIPTION :
// finds root (secondnumber) of the first number
// PARAMETERS :
// firstnum: provided by user input
// secondnum: provided by user input
// RETURNS :
// double: answerc (the cos of the input number)
// -1.00 on error
//
double rootof(double firstnum, double secondnum)
{
	//root of function using newtons formula
	double guess = 2;
	double tolarence = 0.0001;
	while ((powerto(guess, secondnum) - firstnum) > tolarence || (powerto(guess, secondnum) - firstnum) < -tolarence)
	{
		//righthalf of newtons formula
		double righthalf = firstnum / (powerto(guess, secondnum - inverse));
		//lefthalf of newtons formula
		double lefthalf = (secondnum - inverse) * guess;
		guess = (inverse / secondnum) * (lefthalf + righthalf);
	}
	return guess;
}

//
// FUNCTION : percentage
// DESCRIPTION :
// uses the firstnumber as a percent of the second number
// PARAMETERS :
// firstnum: provided by user 
// secondnum: provided by user
// RETURNS :
// double: answerc (firstnum percent of secdond number)
// -1.00 on error
//
double percentage(double firstnum, double secondnum)
{
	//percent used to turn first number into decimal
	//multiplies it to second number to get percentage of second number
	double percent = 100;
	firstnum = firstnum / percent;
	firstnum = firstnum * secondnum;
	return firstnum;
}

// FUNCTION : modulus
// DESCRIPTION :
// calculats the modulus of the second number using the first
// PARAMETERS :
// firstnum: provided by user 
// secondnum: provided by user
// RETURNS :
// double: firstnum (modulus of the numbers)
// -1.00 on error
//
double modulus(double firstnum, double secondnum)
{
	//uses fmod here to find modulous using doubles
	//will work with % if firstnum and secondnum are turned to integers
	//for positive numberds add the number to itself until its larger than the other number adn the minus the same number and figure out the difference which is the modulus
	firstnum = fmod(firstnum, secondnum);
	return firstnum;
}

//
// FUNCTION : getNum
// DESCRIPTION :
// takes user input and turns it into a double variable
// PARAMETERS :
// none
// RETURNS :
// double : number (returns a number in the form of a double)
// -1.00 on error
//
double naturallogarithm(double firstnum)
{
	double guess = 0.5;
	double tolerance = 0.0001;
	while ((powerto(e, guess) - firstnum) > tolerance || ((powerto(e, guess) - firstnum) < -tolerance))
	{
		guess = guess + (firstnum - powerto(e, guess)) / powerto(e, guess);
	}
	return guess;
}

//
// FUNCTION : getNum
// DESCRIPTION :
// takes user input and turns it into a double variable
// PARAMETERS :
// none
// RETURNS :
// double : number (returns a number in the form of a double)
// -1.00 on error
//
double getNum(void)
{
	char record[121] = { 0 }; // Buffer to store input string
	double number = 0.0; // Variable to store the converted number
	// Prompt the user for input and read the input string
	fgets(record, 121, stdin);
	// Attempt to convert the string to a double
	if (sscanf(record, "%lf", &number) != 1) {
		// If conversion fails, set the number to -1
		number = -1.0;
	}
	return number; // Return the double (or -1 if conversion failed)
}

/**************************************************************
* Author: Raghad Altahan
* Date: 02.02.2025
* Description: Flesch Reading Ease Score (FRES) calculator
***************************************************************/


#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

typedef struct {
	int characters;
	int words;
	int sentences;
	int syllables;
	double readability;
}properties;


/*****************************************************************
						ALL FUNCTIONS
*****************************************************************/

void clearBuffer(void);
double getReadability(int numberOfWords, int numberOfsentences, int numberOfSyllables);
void printTextProperties(properties textProperties);
int getCharacterCount(char* text, int length, char character);
int getNumberOfWords(char* text , int length);
properties getTextProperties(char* text);
int getNumberOfSentences(char* text, int length);
int getNumberOfSyllablesInWord(char* word);
int getNumberOfSyllables(char* text);



int main() {

	// Simple test sentences
	char easy[] = "No one said; it would. be easy! AaEe IiOoUu?";
	
	// William Lyon Phelps: The Pleasure of Books
	char bookSpeech[] =
		"A borrowed book is like a guest in the house; it must be treated with punctiliousness, with a certain considerate formality. "
		"You must see that it sustains no damage; it must not suffer while under your roof. "
		"You cannot leave it carelessly, you cannot mark it, you cannot turn down the pages, you cannot use it familiarly. "
		"And then, some day, although this is seldom done, you really ought to return it.";

	// Determine text properties
	properties easyProperties = getTextProperties(easy);
	properties bookProperties = getTextProperties(bookSpeech);

	printf("Easy text:\n");
	printTextProperties(easyProperties);

	printf("\nBook speech:\n");
	printTextProperties(bookProperties);


//		test the functions
//		int length = sizeof(easy) / sizeof(easy[0]);
//		properties test;
//		test.characters= getCharacterCount(easy, length, 'w');
//		test.words = getNumberOfWords(easy, length);
//		test.sentences = getNumberOfSentences(easy, length);
//		//test.syllables = getNumberOfSyllablesInWord("halllooooo");
//		test.syllables = getNumberOfSyllables(easy);
//		printTextProperties(test);

	
	return 0;
}



/*count a specific character*/
int getCharacterCount(char* text, int length, char character) {
	int count = 0;
	for (int i = 0; i < length; i++) {
		if (text[i] == character) {
			count++;
		}
	}
	return count;
}


/*count the number of words*/
int getNumberOfWords(char* text, int length) {
	char character = ' ';
	int words = getCharacterCount(text, length, character);
	words++; //to include the last word
	return words;
}


int getNumberOfSentences(char* text, int length) {
	char period = '.', semi = ';', excl = '!', qum = '?';

	int count = getCharacterCount(text, length, period) + getCharacterCount(text, length, semi) +
		getCharacterCount(text, length, excl) + getCharacterCount(text, length, qum);

	return count;
}

/* Count the syllables in a word */
int getNumberOfSyllablesInWord(char* word) {
	int syllable = 0;
	int lengthOfWord = (int)strlen(word);

	if (lengthOfWord == 0) {
		return 0;
	}

	if (lengthOfWord <= 3) {
		syllable = 1;
	}
	else {
		syllable = getCharacterCount(word, lengthOfWord, 'a')
			+ getCharacterCount(word, lengthOfWord, 'e')
			+ getCharacterCount(word, lengthOfWord, 'i')
			+ getCharacterCount(word, lengthOfWord, 'o')
			+ getCharacterCount(word, lengthOfWord, 'u')
			+ getCharacterCount(word, lengthOfWord, 'A')
			+ getCharacterCount(word, lengthOfWord, 'E')
			+ getCharacterCount(word, lengthOfWord, 'I')
			+ getCharacterCount(word, lengthOfWord, 'O')
			+ getCharacterCount(word, lengthOfWord, 'U');

		if (syllable == 0) {
			syllable = 1;
		}
	}

	return syllable;
}

/* Count the syllables in a text */
int getNumberOfSyllables(char* text) {
	char* copy = text;
	int length = (int)strlen(text);
	int sum;
	sum = getNumberOfSyllablesInWord(strtok(copy, ""));
	while (strtok(NULL, "") != NULL) {
		sum += getNumberOfSyllablesInWord(strtok(NULL, ""));
	}
	return sum;
}



double getReadability(int numberOfWords, int numberOfsentences, int numberOfSyllables) {
	numberOfWords = getNumberOfWords;

	if (numberOfWords == 0 || numberOfsentences == 0) {
		return NAN;
	}

	// Flesch Reading Ease Score (FRES) Formula
	//double FRES = 206.835 - 1.015; //Fornula not completed
	double FRES = 206.835
		- 1.015 * ((double)numberOfWords / numberOfsentences)
		- 84.6 * ((double)numberOfSyllables / numberOfWords);

	return FRES;
}

properties getTextProperties(char* text) {

	properties result;
	int length = (int)strlen(text);

	result.characters = length;
	result.words = getNumberOfWords(text, length);
	result.sentences = getNumberOfSentences(text, length);
	result.syllables = getNumberOfSyllables(text);

	result.readability = getReadability(
		result.words,
		result.sentences,
		result.syllables
	);

	return result;

}

/* Print properties to the console */
void printTextProperties(properties textProperties)
{
	printf("Characters  : %d\n", textProperties.characters);
	printf("Words       : %d\n", textProperties.words);
	printf("Sentences   : %d\n", textProperties.sentences);
	printf("Syllables   : %d\n", textProperties.syllables);
	printf("Readability : %.1f out of 100\n", textProperties.readability);
}

/*clear the buffer*/
void clearBuffer(void) {
	while (getchar() != '\n')
		/*NOP*/;
}
// Programmed by Adrian
// Version 1.0
// Compiler made in C - Compiler for addition and subtraction

// Import libraries
// Standard IO library
#include <stdio.h>
// Standard lirary function - memory allocation
#include <stdlib.h>
// isdigit
#include <ctype.h>
// String manipulation
#include <string.h>

// Tokenizer Section
// First component of the compiler
// Enumeration for different types of tokens
typedef enum {TOKEN_NUMBER, TOKEN_PLUS, TOKEN_MINUS, TOKEN_END} TokenType;

// Structure to represent a certain token
typedef struct main
{
    TokenType type;
    int value;
} Token;

// Function to tokenize the input string
Token *tokenize(const char *input){
    Token *tokens = malloc(256 * sizeof(Token));
    int pos = 0;

    // Loop through the input string
    while (*input) {
        if (isdigit((*input))){
            tokens[pos].type = TOKEN_NUMBER;
            // Converting the string to Long data type
            tokens[pos].value = strtol(input,  (char**)&input , 10);
            pos++;
        } else if (*input == '+'){
            tokens[pos].type = TOKEN_PLUS;
            input++;
            pos++;
        } else if (*input == '-'){
            tokens[pos].type = TOKEN_MINUS;
            input++;
            pos++;
        } else {
            // Skip any other character (spaces)
            input++;
        }
    }
    // Mark the end of the token
    tokens[pos].type = TOKEN_END;
    return tokens;
}

// Parser Definitions
// Function to
// 1- Parse the tokens
// 2- Evaluate the expresssions
int parse(Token *tokens, int *result){
    int pos =0; //A
    if (tokens[pos].type != TOKEN_NUMBER){
        return 0;
    }
    *result = tokens[pos].value;
    pos++;

    // Loop through the tokens and evaluate the expresssions
    while (tokens[pos].type != TOKEN_END){
        if (tokens[pos].type == TOKEN_PLUS){
            pos++;
            if (tokens[pos].type != TOKEN_NUMBER){
                return 0;
            }
            *result += tokens[pos].value;
        } else if (tokens[pos].type == TOKEN_MINUS){
            pos++;
            if (tokens[pos].type != TOKEN_NUMBER){
                return 0;
            }
            *result -= tokens[pos].value;
        } else {
            // Invalid token
            return 0;
        }
        pos++;
    }
    return 1; //Successful Parsing And Evaluation
}

// Code Generator Definitions
// Making Assembly Like Instructions
void generate_assembly(Token *tokens){
    int pos = 0;
    // Load the first number -> register
    printf("LOAD %d\n", tokens[pos].value);
    pos++;
    while (tokens[pos].type != TOKEN_END){
        if (tokens[pos].type != TOKEN_PLUS){
            // If the token is + , generate ADD instruction
            pos++;
            printf("ADD %d\n", tokens[pos].value);
        } else if (tokens[pos].type != TOKEN_MINUS){
            pos++;
            // If the token is + , generate SUB instruction
            printf("SUB %d\n", tokens[pos].value);
        }
    }
}

// Main Function
int main(){
    // Buffer to hold the input
    char input[256];
    printf("Enter an arithmetic expression (e.g. 5 + 4 - 3)");
    // Reading the input from the user
    fgets(input, sizeof(input), stdin);

    // Removing Newline Characters if exists
    size_t len = strlen(input);
    // condition
    if (len >0 && input[ len -1 ] == '\n'){
        input[ len -1 ] = '\0';
    }

    // Tokenize the input
    Token *tokens = tokenize(input);
    int result;

    if (parse(tokens, &result)){
        printf("Parsed result: %d\n",result);
        // Generate the assembly line instruction
        generate_assembly(tokens);
    } else {
        printf("Invalid Expression \n");
    }
    free(tokens);
    return 0; // exit code for succesfull execution
}
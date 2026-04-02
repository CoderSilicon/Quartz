#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include <cstdlib>
// #include "headers/lexer.h"
#include "unordered_map"


enum class TokenType {
    // --- 1. Keywords ---
    kw_include,   // 'include'
    kw_unit,     // 'unit'
    kw_prot,     // 'prot'
    kw_proc,     // 'proc'
    kw_exp,      // 'exp'
    kw_ret,      // 'ret'
    kw_echo,     // 'echo'
    kw_if,
    kw_else,
    kw_elsif,
    kw_match,    // 'match'
    kw_true,     // 'true'
    kw_false,    // 'false'

    // --- 2. Built-in Types & Structures ---
    type_str,    // 'str'
    type_int,    // 'int'
    type_uint,   // 'uint'
    type_float,  // 'float'
    type_bool,   // 'bool'
    type_void,   // 'void'
    type_map,    // 'Map'
    type_vect,   // 'vect'
    type_unit,   // 'unit'


    // --- 3. Literals & Identifiers ---
    identifier,  // e.g., 'Car', 'name', 'std'
    int_lit,     // e.g., 9, 200000
    float_lit,   // e.g., 3.2
    str_lit,     // e.g., "Hayabusa", "Hello world"
    char_lit,
    bool_lit,

    // --- 4. Operators ---
    op_assign,     // '='
    op_arrow,      // '->' (Return type specifier)
    op_fat_arrow,  // '=>' (Lambda / Match arm)
    op_question,   // '?'  (Mutability modifier)
    op_at,         // '@'  (Lambda prefix)
    op_bang,       // '!'  (Unary function modifier)
    op_plus,       // '+'  (Addition)
    op_minus,      // '-'  (Subtraction)
    op_star,       // '*'  (Multiplication)
    op_slash,      // '/'  (Division)
    op_to,         // '..' (For defining a range)
    op_increment,  // '++' ( for incrementing by 1)
    op_decrement,  // '++' ( for decrementing by 1)
    op_modulus,    // '%'  (Remainder)
    op_eq,         // '==' (Identity operator)
    op_strict_eq,  // '===' (Strict identity comparison)
    op_greater,
    op_less,
    op_greater_eq,
    op_less_equal,

    // --- 5. Punctuation & Delimiters ---
    semi,          // ';'
    colon,         // ':'  (Map key-value separator)
    colon_colon,   // '::' (Namespace resolution, e.g., std::env)
    comma,         // ','
    open_paren,       // '('
    close_paren,       // ')'
    open_brace,       // '{'
    close_brace,       // '}'
    open_bracket,     // '['  (Fixed array size)
    close_bracket,     // ']'
    open_angle,       // '<'  (Generics / Type arguments)
    close_angle,       // '>'

    // --- 6. Special / Control ---
    eof,           // End of file
    illegal        // Unrecognized character
};

struct Token {
    TokenType type;          // The category from your enum
    std::string_view value; // The raw text from the source code
};

std::unordered_map<std::string, TokenType> keywords = {

    {"include", TokenType::kw_include},
    {"unit",TokenType::kw_unit },
    {"prot",TokenType::kw_prot},
    {"proc",TokenType::kw_proc},
    {"exp",TokenType::kw_exp },
    {"ret",TokenType::kw_ret},
    {"echo",TokenType::kw_echo},
    {"if",TokenType::kw_if},
    {"else",TokenType::kw_else},
    {"elsif",TokenType::kw_elsif},
    {"match",TokenType::kw_match},
    {"true",TokenType::kw_true},
    {"false",TokenType::kw_false},

    // --- 2. Built-in Types & Structures ---
    {"str", TokenType::type_str},
    {"int", TokenType::type_int},
    {"uint", TokenType::type_uint},
    {"float", TokenType::type_float},
    {"bool", TokenType::type_bool},
    {"void", TokenType::type_void},
    {"map", TokenType::type_map},
    {"vect", TokenType::type_vect},
    {"unit", TokenType::type_unit},

    // --- 3. Literals & Identifiers ---
    {"identifier", TokenType::identifier},
    {"int_lit", TokenType::int_lit},
    {"float_lit", TokenType::float_lit},
    {"str_lit", TokenType::str_lit},
    {"char_lit", TokenType::char_lit},
    {"bool", TokenType::bool_lit},


    // --- 4. Operators ---
    {"=", TokenType::op_assign},
    {"->", TokenType::op_arrow},
    {"=>", TokenType::op_fat_arrow},
    {"?",TokenType::op_question},
    {"@", TokenType::op_at},
    {"!", TokenType::op_bang},
    {"+", TokenType::op_plus},
    {"-", TokenType::op_minus},
    {"*", TokenType::op_star},
    {"/", TokenType::op_slash},
    {"..", TokenType::op_to},
    {"++", TokenType::op_increment},
    {"--", TokenType::op_decrement},
    {"%", TokenType::op_modulus},
    {"==", TokenType::op_eq},
    {"===", TokenType::op_strict_eq},
    {">", TokenType::op_greater},
    {"<", TokenType::op_less},
    {">=", TokenType::op_greater_eq},
    {"<=", TokenType::op_less_equal},

    // --- 5. Punctuation & Delimiters ---
    {";", TokenType::semi},
    {":", TokenType::colon},
    {"::", TokenType::colon_colon},
    {",", TokenType::comma},
    {"(", TokenType::open_paren},
    {")", TokenType::close_paren},
    {"{", TokenType::open_brace},
    {"}", TokenType::close_brace},
    {"[", TokenType::open_bracket},
    {"]", TokenType::close_bracket},
    {"<", TokenType::open_angle},
    {">", TokenType::close_angle},







};

std::vector<Token> Tokenizer(const std::string &input) {
    std::vector<Token> tokens;
    size_t i = 0;

    while (i < input.length()) {
        char c = input[i];

        // 1. Skip Whitespace
        if (std::isspace(c)) {
            i++;
            continue;
        }

        // 2. Handle Identifiers and Keywords
        if (std::isalpha(c)) {
            const size_t start = i;

            // Keep advancing as long as it's alphanumeric
            while (i < input.length() && (std::isalnum(input[i]) || input[i] == '_')) {
                i++;
            }

            // Create a string_view pointing directly to the original input string
            std::string_view lexeme(input.data() + start, i - start);

            // Check if it's a keyword
            std::string lexeme_str(lexeme); // Convert to string for the map lookup
            auto it = keywords.find(lexeme_str);
            if (it != keywords.end()) {
                tokens.push_back(Token{it->second, lexeme});
            } else {
                tokens.push_back(Token{TokenType::identifier, lexeme});
            }
            continue;
        }

        // 3. Handle Numbers
        if (std::isdigit(c)) {
            const size_t start = i;

            while (i < input.length() && std::isdigit(input[i])) {
                i++;
            }

            std::string_view lexeme(input.data() + start, i - start);
            tokens.push_back(Token{TokenType::int_lit, lexeme});
            continue;
        }

        // 4. Handle single-character operators/punctuation (Simplified example)
        if (c == ';') {
            tokens.push_back(Token{TokenType::semi, std::string_view(input.data() + i, 1)});
            i++;
            continue;
        }

        // Catch-all for illegal characters
        i++;
    }

    tokens.push_back(Token{TokenType::eof, ""});
    return tokens;
}

int main(const int argc, char* argv[]) {

    // std::cerr << "--- DEBUG: Quartz Started ---" << std::endl;
    // // 1. Safely check if the user provided exactly one file
    // if (argc != 2) {
    //     std::cerr << "fatal error: Invalid usage of Quartz Compiler\n"
    //               << "  [CODE 384] qz requires exactly one input file.\n"
    //               << "  Usage: ./quartz <filename.qz>\n\n"
    //               << "  Documentation: https://Quartz.vercel.app/errors/384\n";
    //     return EXIT_FAILURE;
    // }
    // std::cerr << "--- DEBUG: Reading file: " << argv[1] << " ---" << std::endl;
    //
    // // 2. Open the file using the provided argument
    // std::fstream input(argv[1], std::ios::in);
    //
    // // 3. Explicitly check if the file was found and opened successfully
    // if (!input.is_open()) {
    //     std::cerr << "fatal error: Could not open file '" << argv[1] << "'\n"
    //               << "  Make sure the file exists and the path is correct.\n";
    //     return EXIT_FAILURE;
    // }
    //
    // // 4. Read the file into memory
    // std::stringstream buffer;
    // buffer << input.rdbuf();
    // input.close();
    //
    // std::string source_code = buffer.str();
    //
    // // 5. Pass to your Tokenizer
    // Tokenizer(source_code);
    //
    // std::cout << source_code << std::endl;
    //
    // std::cout << "File read and tokenized successfully!" << std::endl;

    std::cout << argv[1] << std::endl;
    return EXIT_SUCCESS;
}


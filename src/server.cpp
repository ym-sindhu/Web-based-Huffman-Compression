#include "crow.h"
#include "Huffman.h"
#include <fstream>    
#include <sstream>     
#include <algorithm>   
#include <iterator>   

using namespace std;

string map_to_string(const unordered_map<char, string>& codes) {
    
    string result = "";
    for (const auto& pair : codes) {
      
        string char_key = (pair.first == '\n') ? "\\n" : string(1, pair.first);
        
        result += char_key + "|" + pair.second + ",";
    }
    
    if (!result.empty()) {
        result.pop_back(); 
    }
    
    return result;
}

unordered_map<char, string> string_to_map(const string& codes_str) {

    unordered_map<char, string> codes;
    stringstream ss(codes_str);
    string pair_str;

    while (getline(ss, pair_str, ',')) {

        size_t pipe_pos = pair_str.find('|');

        if (pipe_pos != string::npos) {

            string char_key = pair_str.substr(0, pipe_pos);

            string code = pair_str.substr(pipe_pos + 1);

            char key_char;
            if (char_key == "\\n") {

                key_char = '\n';
            } else if (!char_key.empty()) {

                key_char = char_key[0];
            } else {

                continue;
            }

            codes[key_char] = code;
        }
    }
        return codes;
}


int main() {

    crow::SimpleApp app;
    crow::mustache::set_base("./templates");

    CROW_ROUTE(app, "/")([]() {

        auto page = crow::mustache::load("index.html");

        return page.render();
    });

    CROW_ROUTE(app, "/encode")
        .methods("POST"_method)([](const crow::request& req) {

            crow::multipart::message file_message(req);

            for (const auto& part : file_message.part_map) {

                if (part.first == "inputFile") {

                    const string raw_text = part.second.body;

                    Huffman huffman_engine;
                
                    unordered_map<char, string> huffman_codes;

                    string encoded_bits = huffman_engine.encode(raw_text, huffman_codes);

                    string codes_str = map_to_string(huffman_codes);

                    string compressed_file = codes_str + "\n###HUFFMAN_SEPARATOR###\n" + encoded_bits;

                    double original_bits = raw_text.length() * 8.0;

                    double encoded_bits_count = encoded_bits.length();

                    double compression_ratio = 1.0 - (encoded_bits_count / original_bits);

                    crow::response res(compressed_file);

                    res.set_header("Content-Type", "application/octet-stream");

                    res.set_header("Content-Disposition", "attachment; filename=\"compressed.huff\"");

                    res.set_header("X-Compression-Ratio", to_string(compression_ratio));

                    return res;
            }
        }

        crow::response error_res("Error: File not found in the request.");
        error_res.code = 400;
        return error_res;
    });

    CROW_ROUTE(app, "/decode")
        .methods("POST"_method)([](const crow::request& req) {
        
            crow::multipart::message file_message(req);
        
            for (const auto& part : file_message.part_map) {
        
                if (part.first == "compressedFile") {
        
                    const string compressed_content = part.second.body;
        
                    string separator = "\n###HUFFMAN_SEPARATOR###\n";
                size_t separator_pos = compressed_content.find(separator);
        
                if (separator_pos == string::npos) {
        
                    crow::response error_res("Error: Invalid compressed file format. Please upload a valid .huff file.");
                    error_res.code = 400; 
                    return error_res;
                }
        
                string codes_str = compressed_content.substr(0, separator_pos);
        
                string encoded_data = compressed_content.substr(separator_pos + separator.length());
        
                unordered_map<char, string> huffman_codes = string_to_map(codes_str);
        
                Huffman huffman_engine;
        
                string decoded_text = huffman_engine.decode(encoded_data, huffman_codes);
        
                crow::response res(decoded_text);
        
                res.set_header("Content-Type", "text/plain");
        
                res.set_header("Content-Disposition", "attachment; filename=\"decompressed.txt\"");
        
                return res;
            }
        }
        
        
        crow::response error_res("Error: Compressed file not found in the request.");
        error_res.code = 400; 
        return error_res;
    });

    
    app.port(8080).multithreaded().run();
}
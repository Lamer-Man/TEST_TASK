#include <iostream>
#include <cstring>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string>
#include <sstream>
#include <vector>
#include "calculator.cpp" 

const int PORT = 8080;
const int BUFFER_SIZE = 1024;


std::vector<std::string> split_expressions(const std::string& input, char delimiter = ';') {
    std::vector<std::string> expressions;
    std::stringstream ss(input);
    std::string item;
    while (std::getline(ss, item, delimiter)) {
        // Убираем лишние пробелы в начале/конце выражения
        // (очень простая реализация trim, можно улучшить)
        item.erase(0, item.find_first_not_of(" \t\n\r"));
        item.erase(item.find_last_not_of(" \t\n\r") + 1);
        if (!item.empty()) {
            expressions.push_back(item);
        }
    }
    return expressions;
}



// Вспомогательная функция для очень простого извлечения значения из JSON-подобной строки
std::string extract_value(const std::string& json_str, const std::string& key) {
    // Этот парсер ожидает формат: "ключ": "значение"
    std::string search_key = "\"" + key + "\": \"";
    size_t start_pos = json_str.find(search_key);
    if (start_pos == std::string::npos) {
        // Проверяем также формат для чисел без кавычек, если клиент присылает { "exp": 2+2 }
        search_key = "\"" + key + "\": ";
        start_pos = json_str.find(search_key);
        if (start_pos == std::string::npos) 
            return "";

        start_pos += search_key.length();
        // Ищем конец значения (например, запятую или закрывающую скобку JSON)
        size_t end_pos = json_str.find_first_of(",}", start_pos);
        if (end_pos == std::string::npos) 
            return "";
        return json_str.substr(start_pos, end_pos - start_pos);
    }
    start_pos += search_key.length();
    size_t end_pos = json_str.find("\"", start_pos);
    if (end_pos == std::string::npos) 
        return "";
    return json_str.substr(start_pos, end_pos - start_pos);
}


int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};
    
    // ... (Стандартный код настройки сокета, bind, listen) ...
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) 
    { 
        perror("socket failed"); exit(EXIT_FAILURE); 
    }
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) 
    { 
        perror("setsockopt failed"); exit(EXIT_FAILURE); 
    }
    address.sin_family = AF_INET; 
    address.sin_addr.s_addr = INADDR_ANY; 
    address.sin_port = htons(PORT);
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) 
    { 
        perror("bind failed"); exit(EXIT_FAILURE); 
    }
    if (listen(server_fd, 3) < 0) 
    { 
        perror("listen failed"); exit(EXIT_FAILURE); 
    }

    std::cout << "Server listening on port " << PORT << std::endl;

    while (true) {
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        memset(buffer, 0, BUFFER_SIZE);
        read(new_socket, buffer, BUFFER_SIZE - 1);
        std::string request_str(buffer);

        // --- ЛОГИКА ОБРАБОТКИ ЗАПРОСА ---

        std::string response_body;

        // Ищем тело POST запроса
        size_t body_pos = request_str.find("\r\n\r\n");
        std::string json_request_body = (body_pos != std::string::npos) ? 
                                         request_str.substr(body_pos + 4) : "";

        std::string cmd_value = extract_value(json_request_body, "cmd");
        // exp_value теперь может содержать несколько выражений, разделенных ';'
        std::string raw_exp_value = extract_value(json_request_body, "exp");

        if (!cmd_value.empty() && cmd_value == "echo") {
            response_body = "{ \"res\": \"echo\" }";
        } else if (!raw_exp_value.empty()) {
            
            // --- НОВАЯ ЛОГИКА ОБРАБОТКИ МНОЖЕСТВА ВЫРАЖЕНИЙ ---
            std::vector<std::string> expressions = split_expressions(raw_exp_value, ';');
            double_t last_result = NAN; // Храним результат последнего вычисления

            try {
                for (const std::string& exp : expressions) {
                    std::cout << "Processing expression: " << exp << std::endl;
                    // 1. Переводим инфиксное выражение в ОПН 
                    std::string rpn_expression = to_polish_notation(exp); 
                    
                    // 2. Вычисляем ОПН выражение (может включать присваивание A=5)
                    last_result = calculate(rpn_expression); 
                }

                // Формируем JSON ответ с числом (результат последнего выражения)
                response_body = "{ \"res\": " + std::to_string(last_result) + " }";

            } catch (const std::runtime_error& e) {
                // Если ошибка произошла в середине цепочки выражений, 
                // мы прерываем выполнение и возвращаем ошибку
                response_body = "{ \"error\": \"" + std::string(e.what()) + "\" }";
            } catch (...) {
                response_body = "{ \"error\": \"An unknown error occurred\" }";
            }

        } else {
            response_body = "{ \"error\": \"Invalid request format or unknown command\" }";
        }
        
        // --- ФОРМИРОВАНИЕ HTTP ОТВЕТА ---
        std::string full_response = 
            "HTTP/1.1 200 OK\r\n"
            "Content-Type: application/json\r\n"
            "Content-Length: " + std::to_string(response_body.length()) + "\r\n"
            "\r\n" + response_body;
        
        send(new_socket, full_response.c_str(), full_response.length(), 0);
        close(new_socket);
    }
    close(server_fd);
    return 0;
}
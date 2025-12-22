#include <iostream>
#include <cstring>
#include <string>
#include <sstream>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

const int PORT = 8080;
const std::string SERVER_IP = "127.0.0.1"; // IP вашего сервера
const int BUFFER_SIZE = 1024;

/**
 * @brief Отправляет HTTP POST запрос на сервер и возвращает тело ответа.
 * @param json_payload Тело запроса в формате JSON.
 * @return Тело HTTP ответа в виде строки.
 */
std::string sendRequest(const std::string& json_payload) {
    int sock = 0;
    struct sockaddr_in serv_addr;
    char buffer[BUFFER_SIZE] = {0};

    // 1. Создание сокета клиента
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        std::cerr << "Error: Socket creation error" << std::endl;
        return "";
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);

    // Конвертируем IP адрес из строкового формата в бинарный
    if (inet_pton(AF_INET, SERVER_IP.c_str(), &serv_addr.sin_addr) <= 0) {
        std::cerr << "Error: Invalid address/ Address not supported" << std::endl;
        return "";
    }

    // 2. Подключение к серверу
    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        std::cerr << "Error: Connection Failed. Is the server running on port " << PORT << "?" << std::endl;
        return "";
    }

    // 3. Формирование полного HTTP POST запроса
    std::string full_request = 
        "POST / HTTP/1.1\r\n"
        "Host: " + SERVER_IP + ":" + std::to_string(PORT) + "\r\n"
        "Content-Type: application/json\r\n"
        "Content-Length: " + std::to_string(json_payload.length()) + "\r\n"
        "\r\n" + json_payload;

    // 4. Отправка запроса
    send(sock, full_request.c_str(), full_request.length(), 0);
    // std::cout << "Request sent." << std::endl; // For debugging

    // 5. Чтение ответа от сервера
    read(sock, buffer, BUFFER_SIZE - 1);
    close(sock); // Закрываем соединение сразу после получения ответа

    std::string response_str(buffer);
    
    // 6. Извлечение только тела ответа (простой парсинг HTTP)
    size_t body_pos = response_str.find("\r\n\r\n");
    if (body_pos != std::string::npos) {
        return response_str.substr(body_pos + 4);
    }
    return response_str; // Если не нашли разделитель, возвращаем все, что получили
}

int main(int argc, char const *argv[]) {
    if (argc < 2) {
        std::cout << "Usage:\n";
        std::cout << "  calc -c <command>    (e.g., calc -c echo)\n";
        std::cout << "  calc -e <expression> (e.g., calc -e 2 + 2)\n";
        return EXIT_FAILURE;
    }

    std::string json_payload;
    std::string flag = argv[1];

    if (flag == "-c" && argc >= 3) {
        // Формируем JSON для команды 'echo'
        std::string command_arg = argv[2];
        json_payload = "{ \"cmd\": \"" + command_arg + "\" }";
    } else if (flag == "-e" && argc >= 3) {
        // Собираем все аргументы в одну строку выражения
        std::stringstream ss;
        for (int i = 2; i < argc; ++i) {
            ss << argv[i] << (i == argc - 1 ? "" : " ");
        }
        std::string expression = ss.str();
        // Формируем JSON для вычисления выражения
        json_payload = "{ \"exp\": \"" + expression + "\" }";
    } else {
        std::cerr << "Error: Invalid arguments." << std::endl;
        return EXIT_FAILURE;
    }

    // Отправляем запрос и получаем ответ
    std::string response = sendRequest(json_payload);

    // Очень простой парсинг JSON ответа, чтобы вывести только результат
    // Например, из "{ \"res\": \"echo\" }" хотим получить "echo"
    size_t res_pos = response.find(": ");
    if (res_pos != std::string::npos) {
        std::string value = response.substr(res_pos + 2);
        // Убираем кавычки или скобки в конце, если они есть
        if (value.front() == '"') 
            value.erase(0, 1);
        if (value.back() == '}')
        {
            value.pop_back();
            value.pop_back();
        }
        if (value.back() == '"') 
            value.pop_back();

        std::cout << value << std::endl;
    } else {
        std::cout << response << std::endl; // Выводим весь ответ, если не смогли распарсить
    }


    return EXIT_SUCCESS;
}

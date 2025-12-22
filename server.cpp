#include <iostream>
#include <cstring>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

const int PORT = 8080;
const int BUFFER_SIZE = 1024;

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};
    const char *http_response = 
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: text/plain\r\n"
        "Content-Length: 13\r\n"
        "\r\n"
        "Hello, World!";

    // 1. Создаем сокет
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Опционально: помогает повторно использовать адрес сразу после закрытия
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        perror("setsockopt failed");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY; // Слушаем на всех доступных интерфейсах
    address.sin_port = htons(PORT);

    // 2. Привязываем сокет к порту
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // 3. Начинаем слушать входящие соединения
    if (listen(server_fd, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    std::cout << "Server listening on port " << PORT << std::endl;

    // 4. Бесконечный цикл обработки входящих подключений
    while (true) {
        // Принимаем новое соединение
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        // Читаем входящий HTTP-запрос (поверхностно)
        read(new_socket, buffer, BUFFER_SIZE - 1);
        // std::cout << "Received request:\n" << buffer << std::endl; // Можно раскомментировать для отладки

        // Отправляем HTTP-ответ клиенту
        send(new_socket, http_response, strlen(http_response), 0);
        std::cout << "Response sent." << std::endl;

        // Закрываем сокет клиента
        close(new_socket);
    }

    // Закрываем основной серверный сокет (теоретически недостижимо в этом цикле)
    close(server_fd);

    return 0;
}
/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 7. 3. 2024                 *
 * * * * * * * * * * * * * * * * * * * */

#ifndef IPK24_CHAT_CLIENT_HELPFUL_FUNCTIONS_H
#define IPK24_CHAT_CLIENT_HELPFUL_FUNCTIONS_H

#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <string>

const int NUM_OF_FILE_DESCRIPTORS = 2;
const uint16_t IPK24CHAT_SERVER_PORT = 4567;
const uint32_t IPK24CHAT_DEFAULT_TIMEOUT = 250; // ms
const uint16_t IPK24CHAT_DEFAULT_RETRANSMISSIONS = 3;
const int MAX_PACKET_LENGHT = 1500;
const int ANY_PORT = 0;

struct Args {
    struct sockaddr_in remoteHost = {.sin_family = AF_INET, .sin_port = htons(IPK24CHAT_SERVER_PORT)};
    __socket_type socketType = SOCK_STREAM;
    std::string hostname_ipaddress;
    int udp_timeout = IPK24CHAT_DEFAULT_TIMEOUT;
    u_int16_t udp_retransmissions = IPK24CHAT_DEFAULT_RETRANSMISSIONS;
};

extern bool wasSigint;

/**
 * If sigint occurs check global variable sig::wasSigint
 * @param signal only for compatibility
 */
void signalHandler(int signal);

/**
 * @brief connects socket and returns it
 *
 * Will translate hostname to ip address and
 * creates socket which then is connected to host
 * and the connected socket is returned.
 * Needs to be closed.
 *
 * @param args Client arguments
 * @return socket file descriptor
 */
int connectClientSocket(Args & args);

int prepareWelcomeSocket(Args & args);

/**
 * @brief Sets the socket timeout
 *
 * Can be use only on UDP socket
 *
 * @param args Args command line arguments
 * @param sockfd socket file descriptor
 */
void setSocketTimeout(const Args & args, int sockfd);

/**
 * Parses command line arguments and assigns them in
 * Args structure.
 *
 * @param argc command line argument count
 * @param argv command line arguments in array
 * @return Args structure with parsed command line arguments
 */
Args parse_client_args(int argc, char *argv[]);

/**
 * Parses command line arguments and assigns them in
 * Args structure.
 *
 * @param argc command line argument count
 * @param argv command line arguments in array
 * @return Args structure with parsed command line arguments
 */
Args parse_server_args(int argc, char *argv[]);

#endif //IPK24_CHAT_CLIENT_HELPFUL_FUNCTIONS_H

/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 28. 3. 2024                *
 * * * * * * * * * * * * * * * * * * * */

#ifndef IPK24_CHAT_CLIENT_LOGIC_LOOP_H
#define IPK24_CHAT_CLIENT_LOGIC_LOOP_H

struct Args;

/**
 * Main loop which handles udp logic
 * @param args Arguments from command line
 * @param sockfd already bound to local interface
 */
void UDP_Client_loop(Args args, int sockfd);

/**
 * Main loop which handles tcp logic
 * @param sockfd already connected socket to a server
 */
void TCP_Client_loop(int sockfd);

#endif //IPK24_CHAT_CLIENT_LOGIC_LOOP_H

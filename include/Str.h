/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 23. 2. 2024                *
 * * * * * * * * * * * * * * * * * * * */

#ifndef IPK24_CHAT_CLIENT_STR_H
#define IPK24_CHAT_CLIENT_STR_H

#include <string>
#include <functional>

namespace str {
    const int SECRET_MAXLENGTH = 128;
    const int USERNAME_DISPLAYNAME_CHANNELID_MAXLENGTH = 20;
    const int MESSAGE_CONTENT_MAXLENGTH = 1400;

    /**
     * @brief Converts string to upper case
     * @param input string to be converted
     * @return string in upper case
     */
    std::string to_upper(const std::string &input);

    /**
     * @brief Converts string to lower case
     * @param input string to be converted
     * @return string in lower case
     */
    std::string to_lower(const std::string &input);

    /**
     * @brief Get first word separated by space
     * @param input string text
     * @return string first word in the text
     */
    std::string get_first_word(const std::string &input);

    /**
     * @brief Tells if the string characters correspond to the predicate
     * @param text string text whose characters are tested
     * @param predicate tells if the character is of some type
     * @return true whether the string characters corresponds to the predicate
     */
    bool consistsOf(const std::string &text, const std::function<bool(unsigned char)> &predicate);

    /**
     * @brief Tells if the char is Alpha, Number or Hyphen
     * @param c char to be tested
     * @return true if the char is Alpha, Number or Hyphen
     */
    bool isAlphaNumHyphen(const char &c);

    /**
     * @brief Tells if the char is Visible (Printable) character
     * @param c char to be tested
     * @return true if the char is Visible character
     */
    bool isVisibleChar(const char &c);

    /**
     * @brief Tells if the char is Visible (Printable) character or Space
     * @param c char to be tested
     * @return true if the char is Visible character or Space
     */
    bool isVisibleCharSpace(const char &c);

    /**
     * @brief Tells if the string text is in Username or ChannelID format
     * @param text string to be tested
     * @return true if the text is in Username or ChannelID format
     */
    bool is_username_or_channelId(const std::string &text);

    /**
     * @brief Tells if the string text is valid Secret
     * @param text string to be tested
     * @return true if the text is valid Secret
     */
    bool is_secret(const std::string &text);

    /**
     * @brief Tells if the string text is valid DisplayName
     * @param text string to be tested
     * @return true if the text is valid DisplayName
     */
    bool is_display_name(const std::string &text);

    /**
     * @brief Tells if the string text is valid Message Content
     * @param text string to be tested
     * @return true if the text is valid Message Content
     */
    bool is_msg_content(const std::string &text);
}

#endif //IPK24_CHAT_CLIENT_STR_H

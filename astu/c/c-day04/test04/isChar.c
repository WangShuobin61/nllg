/*************************************************************************
        > File Name: isChar.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月07日 星期二 09时53分40秒
 **********************************************************************/
int isBig(char ch)
{
    return ch >= 'A' && ch <= 'Z';
}
int isSmall(char ch)
{
    return ch >= 'a' && ch <= 'z';
}
int isSum(char ch)
{
    return ch >= '0' && ch <= '9';
}
char toBig(char ch)
{
    if(!isSmall(ch))
        return -1;
    return ch - ('a' - 'A');
}
char toSmall(char ch)
{
    if(!isBig(ch))
        return -1;
    return ch + ('a' - 'A');
}
int toSum(char ch)
{
    if(!isSum(ch))
        return -1;
    return ch - '0';
}

/*
int is_upper(char c)
{
	return c >= 'A' && c <= 'Z';
}

int is_lower(char c)
{
	return c >= 'a' && c <= 'z';
}

int is_digital(char c)
{
	return c >= '0' && c <= '9';
}

char upper_to_lower(char c)
{
	if (!is_upper(c))
		return -1;
	return c + ('a' - 'A');
}

char lower_to_upper(char c)
{
	if (!is_lower(c))
		return -1;
	return c - ('a' - 'A');
}

int digitalchar_to_int(char c)
{
	if (!is_digital(c))
		return -1;
	return c - '0';
}
*/

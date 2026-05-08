#include <vector>
#include <string>
#include <algorithm>
#include <curl/curl.h>
#include <nlohmann/json.hpp>

using namespace std;
using json = nlohmann::json;

size_t callback(void *contents, size_t size, size_t nmemb, string *output)
{
    size_t total = size * nmemb;
    output->append((char *)contents, total);
    return total;
}

string getPage(int page)
{
    string url = "https://jsonmock.hackerrank.com/api/articles?page=" + to_string(page);

    CURL *curl = curl_easy_init();

    string response;

    if (curl)
    {
        curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, callback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, 30L);

        CURLcode res = curl_easy_perform(curl);

        if (res != CURLE_OK)
        {
            response.clear();
        }

        curl_easy_cleanup(curl);
    }

    return response;
}

vector<string> topArticles(int limit)
{
    vector<pair<int, string>> items;

    int page = 1;
    int totalPages = 1;

    while (page <= totalPages)
    {
        string response = getPage(page);

        if (response.empty())
        {
            break;
        }

        try
        {
            json data = json::parse(response);

            totalPages = data["total_pages"].get<int>();

            for (auto &article : data["data"])
            {
                string name = "";

                bool hasTitle = article.contains("title") && !article["title"].is_null();
                bool hasStory = article.contains("story_title") && !article["story_title"].is_null();

                if (hasTitle)
                {
                    name = article["title"].get<string>();
                }
                else if (hasStory)
                {
                    name = article["story_title"].get<string>();
                }
                else
                {
                    continue;
                }

                int comments = 0;

                if (article.contains("num_comments") && !article["num_comments"].is_null())
                {
                    comments = article["num_comments"].get<int>();
                }

                items.push_back({comments, name});
            }
        }
        catch (...)
        {
            break;
        }

        page++;
    }

    sort(items.begin(), items.end(),
        [](const pair<int, string> &a, const pair<int, string> &b)
        {
            if (a.first != b.first)
            {
                return a.first > b.first;
            }

            return a.second > b.second;
        });

    vector<string> result;

    int take = min(limit, (int)items.size());

    for (int i = 0; i < take; i++)
    {
        result.push_back(items[i].second);
    }

    return result;
}

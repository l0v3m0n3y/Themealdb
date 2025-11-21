#ifndef THEMEALDB_H
#define THEMEALDB_H

#include <cpprest/http_client.h>
#include <cpprest/json.h>
#include <pplx/pplx.h>
#include <iostream>
#include <string>
#include <vector>

using namespace web;
using namespace web::http;
using namespace web::http::client;

class Themealdb {
private:
    std::string api_base = "https://www.themealdb.com/api/json/v1";
    http_client_config client_config;
    
    http_request create_request(const std::string& endpoint, const std::string& method, const std::string& data = "") {
        http_request request;
        
        if (method == "GET") {
            request.set_method(methods::GET);
        } else if (method == "POST") {
            request.set_method(methods::POST);
        } else if (method == "PUT") {
            request.set_method(methods::PUT);
        } else if (method == "DEL") {
            request.set_method(methods::DEL);
        }
        
        request.set_request_uri(utility::conversions::to_string_t(endpoint));
        
        // Set headers
        request.headers().add(U("Host"), U("www.themealdb.com"));
        request.headers().add(U("accept"), U("application/json"));
        request.headers().add(U("User-Agent"), U("Mozilla/5.0 (X11; Linux x86_64; rv:109.0) Gecko/20100101 Firefox/115.0"));
        
        if (!data.empty() && (method == "POST" || method == "PUT")) {
            request.set_body(data);
        }
        
        return request;
    }
    
    std::string build_query_params(const std::map<std::string, std::string>& params) {
        if (params.empty()) return "";
        
        std::string query = "?";
        bool first = true;
        for (const auto& param : params) {
            if (!param.second.empty()) {
                if (!first) query += "&";
                // Кодируем значения параметров
                auto encoded_value = web::uri::encode_data_string(utility::conversions::to_string_t(param.second));
                query += param.first + "=" + utility::conversions::to_utf8string(encoded_value);
                first = false;
            }
        }
        return query;
    }
    
    pplx::task<json::value> make_api_call(const std::string& endpoint, const std::string& method, const std::string& data = "") {
        http_client client(utility::conversions::to_string_t(api_base), client_config);
        auto request = create_request(endpoint, method, data);

        return client.request(request)
            .then([](http_response response) {
                if (response.status_code() == status_codes::OK) {
                    return response.extract_json();
                } else {
                    json::value error_obj;
                    error_obj[U("error")] = json::value::string(
                        U("HTTP Error: ") + utility::conversions::to_string_t(std::to_string(response.status_code())));
                    error_obj[U("success")] = json::value::boolean(false);
                    return pplx::task_from_result(error_obj);
                }
            })
            .then([](pplx::task<json::value> previousTask) {
                try {
                    return previousTask.get();
                } catch (const std::exception& e) {
                    json::value error_obj;
                    error_obj[U("error")] = json::value::string(
                        U("Exception: ") + utility::conversions::to_string_t(e.what()));
                    error_obj[U("success")] = json::value::boolean(false);
                    return error_obj;
                }
            });
    }

public:
    Themealdb(){
        client_config.set_validate_certificates(false);
    }

    pplx::task<json::value> get_filter_by(const std::string& category="",const std::string& area="",const std::string& ingredient="") {
        std::map<std::string, std::string> params;
        if (!category.empty()) params["c"] = utility::conversions::to_utf8string(web::uri::encode_data_string(utility::conversions::to_string_t(category)));
        if (!area.empty()) params["a"] = utility::conversions::to_utf8string(web::uri::encode_data_string(utility::conversions::to_string_t(area)));
        if (!ingredient.empty()) params["i"] = utility::conversions::to_utf8string(web::uri::encode_data_string(utility::conversions::to_string_t(ingredient)));
        return make_api_call("/1/filter.php" + build_query_params(params),"GET");
    }

    pplx::task<json::value> get_list_by(const std::string& category="",const std::string& area="",const std::string& ingredient="") {
        std::map<std::string, std::string> params;
        if (!category.empty()) params["c"] = utility::conversions::to_utf8string(web::uri::encode_data_string(utility::conversions::to_string_t(category)));
        if (!area.empty()) params["a"] = utility::conversions::to_utf8string(web::uri::encode_data_string(utility::conversions::to_string_t(area)));
        if (!ingredient.empty()) params["i"] = utility::conversions::to_utf8string(web::uri::encode_data_string(utility::conversions::to_string_t(ingredient)));
        return make_api_call("/1/list.php" + build_query_params(params),"GET");
    }

    pplx::task<json::value> meal_categories() {
        return make_api_call("/1/categories.php","GET");
    }

    pplx::task<json::value> get_meal_by_id(int meal_id) {
        return make_api_call("/1/lookup.php?i=" + std::to_string(meal_id),"GET");
    }

    pplx::task<json::value> random_meal() {
        return make_api_call("/1/random.php","GET");
    }

    pplx::task<json::value> search(const std::string& name="",const std::string& first_letter="") {
        std::map<std::string, std::string> params;
        if (!name.empty()) params["s"] = utility::conversions::to_utf8string(web::uri::encode_data_string(utility::conversions::to_string_t(name)));
        if (!first_letter.empty()) params["f"] = utility::conversions::to_utf8string(web::uri::encode_data_string(utility::conversions::to_string_t(first_letter)));
        return make_api_call("/1/search.php" + build_query_params(params),"GET");
    }
};

#endif


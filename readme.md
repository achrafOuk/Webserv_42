*This project has been created as part of the 42 curriculum by achrafOuk, mtalbi.*

# Webserv

## Description

Webserv is an HTTP/1.x server written in C++98. It implements the core behavior of a web server using a non-blocking event loop driven by `poll()`, while the project configuration controls listening addresses, routes, static files, uploads, error pages, and CGI execution.

The server supports:

- Multiple listening ports and server configurations
- Static website delivery
- `GET`, `POST`, and `DELETE` requests
- File uploads
- Directory listing
- Custom default and error pages
- HTTP redirections
- Route-specific methods, roots, aliases, and upload locations
- CGI execution for PHP, Python, Java, and shell scripts
- Chunked request handling and CGI output generation
- Configurable request body size and idle-client timeout

## Instructions

### Requirements

- A C++ compiler with C++98 support
- GNU Make
- Linux or macOS operating environment (this project is not supported on Windows because it uses `poll()`)
- `poll()`
- One of the CGI interpreters used by the configuration, for example `php-cgi`, `python3`, `bash`, or `java` (optional).

### Compilation

From the repository root, compile the server:

```bash
make
```

Useful Makefile rules:

```bash
make        # Compile webserv
make clean  # Remove compiled object files
make fclean # Remove object files and the webserv executable
make re     # Rebuild from scratch
```

The project is compiled with C++98 and the warnings `-Wall -Wextra -Werror`.

### Running the server

Run with the default configuration:

```bash
./webserv
```

Run with a specific configuration file:

```bash
./webserv config/website.config
./webserv config/dashboard.config
./webserv config/default.config
```

The executable accepts at most one configuration file as a parameter. Supplying a configuration file is optional:

- [`config/website.config`](config/website.config) - serves the main static and CGI-powered website
- [`config/dashboard.config`](config/dashboard.config) - serves the dashboard configuration
- [`config/default.config`](config/default.config) - used automatically when no configuration file is provided

You can create and provide any other configuration file in the same NGINX-inspired format.

After starting the server, open a browser and visit:

- `http://127.0.0.1:8080/`
- `http://127.0.0.1:5137/` when using `config/website.config`

Stop the server with `Ctrl+C`.

## Configuration

Configuration files are optional. If no file is passed to the executable, the server automatically uses `config/default.config`. When a file is provided, it is passed as the only executable argument.

The configuration format is inspired by NGINX configuration files. Example configurations are available in [`config/`](config/), including [`website.config`](config/website.config), [`dashboard.config`](config/dashboard.config), and [`default.config`](config/default.config).

A server block may define:

- `listen` and `host`
- `server_name`
- `error_page`
- `client_max_body_size`
- `root`
- `index`
- `autoindex`
- `allow_methods`
- `location` blocks
- `alias`
- `upload_path`
- `cgi_path`
- `cgi_ext`

Example:

```nginx
server {
    listen 8080;
    host 127.0.0.1;
    server_name localhost;
    root /www/static-pages;
    index index.html;
    allow_methods GET POST DELETE;
    autoindex on;

    location cgi-bin {
        cgi_path /usr/bin/php-cgi /bin/python3;
        cgi_ext .php .py;
    }
}
```

## Testing

Test the server with a browser, `curl`, Telnet, or a dedicated script. For example:

```bash
# GET a static page
curl -i http://127.0.0.1:8080/

# Upload a file
curl -i -F "file=@test.txt" http://127.0.0.1:8080/upload/

# DELETE a resource
curl -i -X DELETE http://127.0.0.1:8080/path/to/file

# Send a manual HTTP request
printf "GET / HTTP/1.1\r\nHost: localhost\r\nConnection: close\r\n\r\n" | nc 127.0.0.1 8080
```

The repository includes static pages, CGI examples, upload examples, and custom error pages:

- [`www/static-pages/`](www/static-pages/)
- [`www/cgi-files/`](www/cgi-files/)
- [`error_pages/`](error_pages/)

## Project structure

- `main.cpp` - Program entry point and server startup
- `src/` - Configuration parsing, server hosts, and shared server types
- `http_handle/` - HTTP request parsing, routing, responses, methods, and CGI handling
- `config/` - Example server configurations
- `www/` - Static content, upload forms, and CGI examples
- `error_pages/` - Default error responses

## Resources

- [MDN - HTTP overview](https://developer.mozilla.org/en-US/docs/Web/HTTP/Overview)
- [RFC 9110 - HTTP Semantics](https://www.rfc-editor.org/rfc/rfc9110)
- [RFC 9112 - HTTP/1.1](https://www.rfc-editor.org/rfc/rfc9112)
- [RFC 3875 - CGI Version 1.1](https://www.rfc-editor.org/rfc/rfc3875)
- [IANA - HTTP Status Codes](https://www.iana.org/assignments/http-status-codes/http-status-codes.xhtml)
- [NGINX configuration documentation](https://nginx.org/en/docs/)
- [Beej's Guide to Network Programming](https://beej.us/guide/bgnet/)
- [man7 - poll(2)](https://man7.org/linux/man-pages/man2/poll.2.html)

These references were used to understand HTTP message structure, status codes, sockets, non-blocking I/O, and CGI behavior. NGINX was used as a behavioral reference while comparing headers and responses.

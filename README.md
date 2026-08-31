# TCP Echo Server

A simple multithreaded TCP echo server written in C++ using the **Winsock API**.

The server accepts TCP connections from clients and echoes the received byte stream back to the corresponding client. Since it uses Winsock directly, the current implementation is intended for **Windows** and is not portable to other operating systems without modification.

This project is also intended to serve as a foundation for several future networking projects, including:

* A mini HTTP server
* A chat server
* A custom-protocol server
* Other networking experiments

## Status: Work in Progress

This is an experimental/educational TCP server and is currently under active development. Its use for anything other than testing and experimentation is strongly discouraged. Any use of this project is at your own risk.


## Features

* TCP-based client/server communication
* Multithreaded client handling
* Byte-stream echoing
* Built using the Windows Winsock API

## Building

You may compile the project using a suitable C or C++ compiler with Winsock support.

For example, with MinGW-w64:

```bash
g++ server.cpp -o server.exe -lws2_32
```

The exact compilation command may vary depending on your compiler and project structure.

## Usage

This server is primarily intended for learning, development, and experimentation.

To test it across devices:

1. Make sure the client and server devices are connected to the same network.
2. Start the server on the host machine.
3. Determine the host machine's local IP address.
4. Connect the client to that IP address and the port on which the server is listening.
5. Send data from the client. The server should echo the received byte stream back.

### Disconnecting a Client

The current implementation uses the byte sequence representing the ASCII string `bye` as a client disconnect command:

```text
62 79 65
```

This corresponds to:

```text
b   y   e
```

The exact disconnect behavior depends on the implementation of the server.

## Security Notice

This project is an educational networking project and should not be considered production-ready.

TCP servers exposed to untrusted networks can receive malformed, unexpected, or deliberately hostile input. If you are testing the server on a network containing devices you do not trust, exercise appropriate caution.

Do not expose the server to the public Internet unless you understand and have addressed the relevant security and reliability issues.

If you find a vulnerability, bug, or other issue, please report it. Feedback and security testing are greatly appreciated.

## Contributing

Contributions are welcome, particularly from developers and students interested in:

* C/C++ networking
* Operating systems
* Computer networks
* Socket programming
* Concurrent programming
* Server architecture

A general understanding of C/C++, operating-system concepts, sockets, and networking will be useful when working with this project.

## License

This project is currently **unlicensed**.

A license such as the **MIT License** can be added if you intend to explicitly permit others to use, modify, and redistribute the code.

## Contact

For questions, feedback, or issue reports:

**Email:** [aakifkhan4357@gmail.com](mailto:aakifkhan4357@gmail.com)

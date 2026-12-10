# Websocket Echo

The JavaScript client-server solution for asyncronous communication via the WebSocket.

Install CLI tool

```bash
cargo install websocat
```

## Check CLI tool

Start WebSocket server:

```bash
websocat -s 8080
```

Run WebSocket client:

```bash
websocat ws://127.0.0.1:8080
```

Now you can type in the client and see the messages on the server side.

## Pure echo
Run the server:
```bash
node ./echo-server.js
```

Then run 2 or more clients by websocat CLI tool:

```bash
websocat ws://127.0.0.1:8080
```

Typing in one client visible in the all other connected clients.

## Single channel public chat


/**
 * WS -- Controller --* Channel *-- Storage
 *          |              *
 *          |--* Client *--|
 */
const crypto = require('node:crypto');
const WebSocket = require('ws');
const { Level } = require('level');

const db = new Level('example', { valueEncoding: 'json' })

const Controller = (wsServer) => {
    const clients = {};
    const ctrl = {
        onConnect: (ws) => {
            const client = {
                id: crypto.randomUUID(),
                ws,
            }
            clients[ws] = client;
            console.log('Client connected');
        },
        onClose: (ws) => {
            clients[ws] = null;
            console.log('Client disconnected');
        },
        onMessage: (ws, message) => {
            const size = Buffer.byteLength(message);
            console.log(`Received [${size}]: ${message.toString().trimEnd()}`);
            for (const _client of clients) {
                if (_client.id !== client.id) {
                    _client.send(message);
                }
            }
        }
    };
    wsServer.ctrl = ctrl;
    return ctrl;
};


const WsServer = () => ({
    listen() {
        this.server = new WebSocket.Server({ port: 8080 });
        this.server.on('connection', (ws) => {
            this.ctrl.onConnect(ws);
            ws.on('message', (message) => {
                ctrl.onMessage(ws, message);
            });
            ws.on('close', () => {
                this.ctrl.onClose(ws);
            });
        });
        console.log('WebSocket server running on ws://localhost:8080');
    }
});

const wsServer = WsServer();
wsServer.listen();

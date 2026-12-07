"""checkstock API service.

Run locally:
    python main.py
"""

from aiohttp import web

async def ping(request):
    # return web.Response(text="pong")
    return web.json_response({"status": "ok"})

app = web.Application()
app.router.add_get("/ping", ping)

if __name__ == "__main__":
    web.run_app(app, host="0.0.0.0", port=8000)

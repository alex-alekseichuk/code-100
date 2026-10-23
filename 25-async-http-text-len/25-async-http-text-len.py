#!/usr/bin/env python3
import asyncio
import httpx


async def get_data(client: httpx.AsyncClient, url: str) -> str | None:
    try:
        response = await client.get(url)
        response.raise_for_status()
        return response.text
    except httpx.HTTPError:
        return None

async def get_data_len(client: httpx.AsyncClient, url: str) -> int | None:
    text = await get_data(client, url)
    if text is None:
        return None
    return len(text)

async def main():
    urls = [
        "https://jsonplaceholder.typicode.com/posts/1",
        "https://http.codes/200",
    ]
    async with httpx.AsyncClient(timeout=10.0) as client:
        results = await asyncio.gather(*(get_data_len(client, url) for url in urls))
    for text in results:
        print(text)


asyncio.run(main())

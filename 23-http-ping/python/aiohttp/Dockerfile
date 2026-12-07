# docker build -t aiohttp-server .
# docker run --rm -p 8000:8000 aiohttp-server
FROM python:3.13-slim

WORKDIR /app

COPY requirements.txt .
RUN pip install --no-cache-dir -r requirements.txt

COPY main.py .

EXPOSE 8000

CMD ["python", "main.py"]
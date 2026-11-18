#!/usr/bin/env dotnet

using var httpClient = new HttpClient();

var urls = new[]
{
    "https://jsonplaceholder.typicode.com/posts/1",
    "https://http.codes/200"
};

var tasks = urls.Select(GetDataLengthAsync);

var lengths = await Task.WhenAll(tasks);

for (var i = 0; i < urls.Length; i++)
{
    Console.WriteLine(lengths[i]);
}

return 0;

async Task<int> GetDataLengthAsync(string url)
{
    var content = await GetDataAsync(url);
    return content.Length;
}

async Task<string> GetDataAsync(string url)
{
    return await httpClient.GetStringAsync(url);
}

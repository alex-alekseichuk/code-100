export const input = (() => {
    let buffer = '';
    const queue = [];

    process.stdin.setEncoding('utf8');

    process.stdin.on('data', chunk => {
        buffer += chunk;

        while (true) {
            const newline = buffer.indexOf('\n');

            if (newline === -1 || queue.length === 0)
                break;

            const line = buffer.slice(0, newline).replace(/\r$/, '');
            buffer = buffer.slice(newline + 1);

            queue.shift()(line);
        }
    });

    process.stdin.resume();

    return (prompt = '') => {
        process.stdout.write(prompt);

        return new Promise(resolve => {
            queue.push(resolve);

            const newline = buffer.indexOf('\n');

            if (newline !== -1) {
                const line = buffer.slice(0, newline).replace(/\r$/, '');
                buffer = buffer.slice(newline + 1);

                queue.shift()(line);
            }
        });
    };
})();

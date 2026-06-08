
const title = document.createElement('h1');
title.textContent = 'Мой динамический список';
document.body.append(title);


const list = document.createElement('ul');
const startItems = ['Первый элемент', 'Второй элемент', 'Третий элемент'];

startItems.forEach(text => {
    const li = document.createElement('li');
    li.textContent = text;
    list.append(li);
});

document.body.append(list);


const button = document.createElement('button');
button.textContent = 'Добавить / удалить элемент';
document.body.append(button);


let toggle = true;
let counter = 1;

button.addEventListener('click', () => {
    if (toggle) {
        
        const newItem = document.createElement('li');
        newItem.textContent = `Новый элемент ${counter++}`;
        
        list.append(newItem);
        button.textContent = 'Удалить элемент';
    } else {
        
        if (list.lastChild) {
            list.removeChild(list.lastChild);
        }
        button.textContent = 'Добавить элемент';
    }
    toggle = !toggle; 
});
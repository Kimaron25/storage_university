let name = "Кофелейк";
let averageBill = 500;
let hasDelivery = true;

console.log(`Кафе ${name} средний чек ${averageBill}₽ доставка: ${hasDelivery ? "есть" : "нет"}`);

console.log(`${averageBill <500 ? "Дешево и сердито " :
            averageBill <= 1000 ? "Средний уровень " :
            "Премиум кофе"
}`);

let orders = [120, 560, 310 , 800, 250];

let sum = 0;

for(let i = 0; i< orders.length ; i++){
    if(orders[i]>300){
        sum+= orders[i];
    }
}

console.log(`Сумма всех заказов больше 300: ${sum}`);


let menu = ["кофе", "чай", "круассан", "сэндвич"];
console.log("Исходный массив:", menu);

menu.push("десерт");
console.log("После добавления 'десерт':", menu);

let removedItem = menu.shift();
console.log("После удаления первого элемента:", menu);
console.log("Удаленный элемент:", removedItem);

function calcDiscount(price) {
    const discount = 0.15;
    const discountedPrice = price * (1 - discount);
    return discountedPrice;
}

console.log("Проверка функции calcDiscount:");
console.log(`Цена 1000₽ со скидкой: ${calcDiscount(1000)}₽`);
console.log(`Цена 500₽ со скидкой: ${calcDiscount(500)}₽`);
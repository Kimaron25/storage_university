
describe('Арифметические функции', function() {
    
    describe('Функция add()', function() {
        it('должна корректно складывать положительные числа', function() {
            expect(add(2, 3)).to.equal(5);
            expect(add(10, 15)).to.equal(25);
            expect(add(0, 5)).to.equal(5);
        });

        it('должна корректно складывать отрицательные числа', function() {
            expect(add(-2, -3)).to.equal(-5);
            expect(add(-10, 5)).to.equal(-5);
            expect(add(5, -3)).to.equal(2);
        });

        it('должна корректно складывать десятичные числа', function() {
            expect(add(2.5, 3.7)).to.be.closeTo(6.2, 0.001);
            expect(add(0.1, 0.2)).to.be.closeTo(0.3, 0.001);
        });
    });

    describe('Функция subtract()', function() {
        it('должна корректно вычитать положительные числа', function() {
            expect(subtract(5, 3)).to.equal(2);
            expect(subtract(10, 15)).to.equal(-5);
            expect(subtract(0, 5)).to.equal(-5);
        });

        it('должна корректно вычитать отрицательные числа', function() {
            expect(subtract(-2, -3)).to.equal(1);
            expect(subtract(-10, 5)).to.equal(-15);
            expect(subtract(5, -3)).to.equal(8);
        });

        it('должна корректно вычитать десятичные числа', function() {
            expect(subtract(5.5, 2.3)).to.be.closeTo(3.2, 0.001);
            expect(subtract(0.3, 0.1)).to.be.closeTo(0.2, 0.001);
        });
    });

    describe('Функция multiply()', function() {
        it('должна корректно умножать положительные числа', function() {
            expect(multiply(2, 3)).to.equal(6);
            expect(multiply(10, 15)).to.equal(150);
            expect(multiply(0, 5)).to.equal(0);
        });

        it('должна корректно умножать отрицательные числа', function() {
            expect(multiply(-2, -3)).to.equal(6);
            expect(multiply(-10, 5)).to.equal(-50);
            expect(multiply(5, -3)).to.equal(-15);
        });

        it('должна корректно умножать десятичные числа', function() {
            expect(multiply(2.5, 4)).to.equal(10);
            expect(multiply(0.1, 0.2)).to.be.closeTo(0.02, 0.001);
        });
    });

    describe('Функция divide()', function() {
        it('должна корректно делить положительные числа', function() {
            expect(divide(6, 3)).to.equal(2);
            expect(divide(10, 2)).to.equal(5);
            expect(divide(15, 4)).to.equal(3.75);
        });

        it('должна корректно делить отрицательные числа', function() {
            expect(divide(-6, -3)).to.equal(2);
            expect(divide(-10, 2)).to.equal(-5);
            expect(divide(15, -3)).to.equal(-5);
        });

        it('должна корректно делить десятичные числа', function() {
            expect(divide(5.5, 2)).to.equal(2.75);
            expect(divide(0.6, 0.2)).to.equal(3);
        });

        it('должна выбрасывать ошибку при делении на ноль', function() {
            expect(() => divide(10, 0)).to.throw(Error, "Division by zero");
            expect(() => divide(-5, 0)).to.throw(Error, "Division by zero");
            expect(() => divide(0, 0)).to.throw(Error, "Division by zero");
        });
    });
});
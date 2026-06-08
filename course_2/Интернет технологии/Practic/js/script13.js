function createCalc(expression, defaults = {}) {
    
    const calcExpression = expression;
    const calcDefaults = { ...defaults };
    
    
    const compute = function(overrides = {}) {
        const finalValues = { ...calcDefaults, ...overrides };
        
        
        const keys = Object.keys(finalValues);
        const values = Object.values(finalValues);
        
        try {
            
            const func = new Function(
                ...keys,
                `with (Math) { return ${calcExpression}; }`
            );
            
            return func(...values);
        } catch (error) {
            throw new Error(`Calculation error: ${error.message}`);
        }
    };
    
    
    compute.getExpression = function() {
        return calcExpression;
    };
    
    compute.getDefaults = function() {
        return { ...calcDefaults };
    };
    
    return compute;
}


const expressionInput = document.getElementById('expression');
const defaultsInput = document.getElementById('defaults');
const overridesInput = document.getElementById('overrides');
const calculateBtn = document.getElementById('calculateBtn');
const createCalcBtn = document.getElementById('createCalcBtn');
const calculationResult = document.getElementById('calculationResult');
const expressionInfo = document.getElementById('expressionInfo');
const defaultsInfo = document.getElementById('defaultsInfo');
const testResults = document.getElementById('testResults');

let currentCalculator = null;


function createNewCalculator() {
    try {
        const expression = expressionInput.value.trim();
        const defaults = JSON.parse(defaultsInput.value || '{}');
        
        currentCalculator = createCalc(expression, defaults);
        
        
        expressionInfo.innerHTML = `<div class="info-item"><strong>Expression:</strong> ${currentCalculator.getExpression()}</div>`;
        defaultsInfo.innerHTML = `<div class="info-item"><strong>Defaults:</strong> ${JSON.stringify(currentCalculator.getDefaults())}</div>`;
        
        showMessage('Calculator created successfully!', 'success');
        runTestCases();
        
    } catch (error) {
        showMessage(`Error creating calculator: ${error.message}`, 'error');
    }
}


function calculateResult() {
    if (!currentCalculator) {
        showMessage('Please create a calculator first!', 'error');
        return;
    }
    
    try {
        const overrides = JSON.parse(overridesInput.value || '{}');
        const result = currentCalculator(overrides);
        
        calculationResult.innerHTML = `
            <div class="result-value">${result}</div>
            <div style="margin-top: 10px; font-size: 0.9em;">
                Expression: ${currentCalculator.getExpression()}<br>
                With values: ${JSON.stringify({...currentCalculator.getDefaults(), ...overrides})}
            </div>
        `;
        
    } catch (error) {
        calculationResult.innerHTML = `
            <div class="result-value error">Error</div>
            <div style="margin-top: 10px; color: #ff4444;">${error.message}</div>
        `;
    }
}


function runTestCases() {
    if (!currentCalculator) return;
    
    const tests = [
        {
            name: "Basic calculation with defaults",
            overrides: {},
            expected: null 
        },
        {
            name: "Calculation with overrides",
            overrides: JSON.parse(overridesInput.value || '{}'),
            expected: null
        }
    ];
    
    testResults.innerHTML = '';
    
    tests.forEach((test, index) => {
        try {
            const result = currentCalculator(test.overrides);
            const testElement = document.createElement('div');
            testElement.className = 'test-case success';
            testElement.innerHTML = `
                <h4>Test ${index + 1}: ${test.name}</h4>
                <div><strong>Overrides:</strong> ${JSON.stringify(test.overrides)}</div>
                <div><strong>Result:</strong> <span class="test-result">${result}</span></div>
            `;
            testResults.appendChild(testElement);
        } catch (error) {
            const testElement = document.createElement('div');
            testElement.className = 'test-case error';
            testElement.innerHTML = `
                <h4>Test ${index + 1}: ${test.name}</h4>
                <div><strong>Error:</strong> ${error.message}</div>
            `;
            testResults.appendChild(testElement);
        }
    });
}


function showMessage(message, type = 'info') {
    const messageDiv = document.createElement('div');
    messageDiv.className = `test-case ${type}`;
    messageDiv.textContent = message;
    testResults.insertBefore(messageDiv, testResults.firstChild);
    
    
    setTimeout(() => {
        if (messageDiv.parentNode) {
            messageDiv.parentNode.removeChild(messageDiv);
        }
    }, 3000);
}


function initialize() {
    
    createNewCalculator();
    
    
    calculateBtn.addEventListener('click', calculateResult);
    createCalcBtn.addEventListener('click', createNewCalculator);
    
    
    const quickExamples = [
        { expr: "x + y * z", defs: '{"x": 2, "y": 3, "z": 4}' },
        { expr: "sin(x) + cos(y)", defs: '{"x": 0, "y": 0}' },
        { expr: "sqrt(a * a + b * b)", defs: '{"a": 3, "b": 4}' },
        { expr: "pow(x, 2) + log(y)", defs: '{"x": 5, "y": 10}' }
    ];
    
    const examplesDiv = document.createElement('div');
    examplesDiv.className = 'test-cases';
    examplesDiv.innerHTML = '<h3>Quick Examples</h3>';
    
    quickExamples.forEach((example, index) => {
        const exampleBtn = document.createElement('button');
        exampleBtn.textContent = `Example ${index + 1}`;
        exampleBtn.style.margin = '5px';
        exampleBtn.style.fontSize = '14px';
        exampleBtn.onclick = () => {
            expressionInput.value = example.expr;
            defaultsInput.value = example.defs;
            overridesInput.value = '{}';
            createNewCalculator();
        };
        examplesDiv.appendChild(exampleBtn);
    });
    
    document.querySelector('.results').insertBefore(examplesDiv, document.querySelector('.test-cases'));
}


document.addEventListener('DOMContentLoaded', initialize);
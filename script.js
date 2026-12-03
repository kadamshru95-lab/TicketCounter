let customers = [];
let score = 0;
let sold = 0;
let lives = 3;
let anger = 0;

let currentQuestion = null;

let questions = [
    {
        question: "Which data structure follows FIFO?",
        options: ["Stack", "Queue", "Tree"],
        answer: 1
    },
    {
        question: "Which data structure follows LIFO?",
        options: ["Queue", "Array", "Stack"],
        answer: 2
    },
    {
        question: "Which operation inserts an element in Queue?",
        options: ["Push", "Enqueue", "Pop"],
        answer: 1
    },
    {
        question: "Which operation removes an element from Queue?",
        options: ["Dequeue", "Push", "Insert"],
        answer: 0
    }
];

let customerID = 1;

// Add Customer - ENQUEUE
function addCustomer() {

    customers.push({
        id: customerID++,
        name: "Customer",
        anger: 0
    });

    updateDashboard();

    showMessage("Customer added successfully!");
}

// Display Queue
function updateDashboard() {

    let queue = document.getElementById("queue");

    queue.innerHTML = "";

    if (customers.length === 0) {
        queue.innerHTML = "No Customers Waiting";
    }

    customers.forEach((c, index) => {

        let div = document.createElement("div");

        div.className = "customer-item";

        div.innerHTML =
            (index === 0 ? "FRONT ➜ " : "") +
            c.name + " " + c.id;

        queue.appendChild(div);
    });

    document.getElementById("score").innerText = score;

    document.getElementById("sold").innerText = sold;

    document.getElementById("lives").innerText =
        "❤️".repeat(lives) + "🖤".repeat(3-lives);

    document.getElementById("total").innerText =
        customers.length;
}

// Serve Customer
function serveCustomer() {

    if (lives <= 0) {
        showMessage("GAME OVER!");
        return;
    }

    if (customers.length === 0) {
        showMessage("Please add a customer first!");
        return;
    }

    currentQuestion =
        questions[Math.floor(Math.random() * questions.length)];

    document.getElementById("customer").innerText =
        "Serving Customer " + customers[0].id;

    document.getElementById("question").innerText =
        currentQuestion.question;

    let options = document.getElementById("options");

    options.innerHTML = "";

    currentQuestion.options.forEach((option, index) => {

        let button = document.createElement("button");

        button.className = "option";

        button.innerText = option;

        button.onclick = function() {
            checkAnswer(index);
        };

        options.appendChild(button);
    });

    showMessage("Choose the correct answer!");
}

// Check Answer
function checkAnswer(selected) {

    if (!currentQuestion || customers.length === 0) return;

    if (selected === currentQuestion.answer) {

        score += 10;
        sold++;

        showMessage("Correct Answer! 🎉 Ticket Sold!");

        customers.shift();

        anger = 0;

    } else {

        anger += 1;

        customers[0].anger = anger;

        showMessage("Wrong Answer! Customer is angry!");

        if (anger >= 3) {

            customers.shift();

            lives--;

            anger = 0;

            showMessage("Customer left! One life lost.");
        }
    }

    document.getElementById("anger").style.width =
        (anger / 3 * 100) + "%";

    currentQuestion = null;

    document.getElementById("customer").innerText =
        "Waiting for next customer...";

    document.getElementById("question").innerText =
        "Click Serve Customer to continue";

    document.getElementById("options").innerHTML = "";

    updateDashboard();

    if (lives === 0) {
        showMessage("GAME OVER! Final Score: " + score);
    }
    else if (customers.length === 0) {
        showMessage("All customers served or left! 🎉");
    }
}

// Display Message
function showMessage(message) {

    document.getElementById("message").innerText =
        message;
}

// Restart Game
function resetGame() {

    customers = [];

    score = 0;
    sold = 0;
    lives = 3;
    anger = 0;
    customerID = 1;
    currentQuestion = null;

    document.getElementById("anger").style.width = "0%";

    document.getElementById("customer").innerText =
        "Waiting for Customer...";

    document.getElementById("question").innerText =
        "Click Serve Customer to Start";

    document.getElementById("options").innerHTML = "";

    showMessage("Game Restarted!");

    updateDashboard();
}

updateDashboard();
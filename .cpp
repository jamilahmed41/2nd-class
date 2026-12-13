
// =====================================
// MEDICINE REDISTRIBUTION SYSTEM
// =====================================

// Demo data
const defaultMedicines = [
    {
        id: 1,
        name: "Paracetamol",
        facility: "City Hospital",
        quantity: 50,
        expiry: "2027-06-15",
        batch: "B101",
        condition: "Good"
    },
    {
        id: 2,
        name: "Amoxicillin",
        facility: "Green Clinic",
        quantity: 30,
        expiry: "2027-03-10",
        batch: "B102",
        condition: "Good"
    },
    {
        id: 3,
        name: "Vitamin C",
        facility: "City Hospital",
        quantity: 40,
        expiry: "2027-09-20",
        batch: "B103",
        condition: "Good"
    },
    {
        id: 4,
        name: "Paracetamol",
        facility: "Central Clinic",
        quantity: 25,
        expiry: "2027-01-15",
        batch: "B104",
        condition: "Good"
    }
];

const defaultRequests = [
    {
        id: 1,
        facility: "North Clinic",
        medicine: "Paracetamol",
        quantity: 20,
        priority: "High"
    },
    {
        id: 2,
        facility: "South Hospital",
        medicine: "Amoxicillin",
        quantity: 15,
        priority: "Medium"
    },
    {
        id: 3,
        facility: "West Clinic",
        medicine: "Vitamin C",
        quantity: 10,
        priority: "Low"
    }
];

let medicines = loadData("medicines", defaultMedicines);
let requests = loadData("requests", defaultRequests);

// Load saved data from browser storage
function loadData(key, defaultValue) {
    const saved = localStorage.getItem(key);

    if (saved) {
        try {
            return JSON.parse(saved);
        } catch (error) {
            console.log("Could not load saved data.");
        }
    }

    return defaultValue;
}

// Save data in browser storage
function saveData() {
    localStorage.setItem("medicines", JSON.stringify(medicines));
    localStorage.setItem("requests", JSON.stringify(requests));
}

// Prevent user-entered text from being interpreted as HTML
function escapeHTML(value) {
    return String(value).replace(/[&<>"']/g, function(character) {
        const replacements = {
            "&": "&amp;",
            "<": "&lt;",
            ">": "&gt;",
            '"': "&quot;",
            "'": "&#039;"
        };

        return replacements[character];
    });
}

// =====================================
// NAVIGATION
// =====================================

function showSection(sectionId) {
    const sections = document.querySelectorAll(".section");

    sections.forEach(function(section) {
        section.classList.remove("active");
    });

    document.getElementById(sectionId).classList.add("active");

    updateDashboard();
}

// =====================================
// DASHBOARD
// =====================================

function updateDashboard() {
    document.getElementById("totalMedicines").textContent =
        medicines.length;

    const total = medicines.reduce(function(sum, item) {
        return sum + Number(item.quantity);
    }, 0);

    document.getElementById("totalQuantity").textContent = total;

    document.getElementById("totalRequests").textContent =
        requests.length;

    const today = new Date();
    today.setHours(0, 0, 0, 0);

    const soon = medicines.filter(function(item) {
        const expiry = new Date(item.expiry + "T00:00:00");
        const days = Math.ceil((expiry - today) / 86400000);

        return days >= 0 && days <= 30;
    });

    document.getElementById("expiringSoon").textContent =
        soon.length;

    const expiryList = document.getElementById("expiryList");

    if (medicines.length === 0) {
        expiryList.innerHTML = "<p>No medicine batches available.</p>";
        return;
    }

    const sorted = [...medicines].sort(function(a, b) {
        return new Date(a.expiry) - new Date(b.expiry);
    });

    expiryList.innerHTML = sorted.slice(0, 5).map(function(item) {
        const days = Math.ceil(
            (new Date(item.expiry + "T00:00:00") - today) / 86400000
        );

        let message = "Expires in " + days + " days";

        if (days < 0) {
            message = "Expired";
        } else if (days === 0) {
            message = "Expires today";
        }

        return `
            <div class="result-item">
                <strong>${escapeHTML(item.name)}</strong>
                — ${escapeHTML(item.facility)}
                <p>Expiry: ${escapeHTML(item.expiry)}</p>
                <p class="${days <= 30 ? "warning" : ""}">
                    ${escapeHTML(message)}
                </p>
            </div>
        `;
    }).join("");
}

// =====================================
// MEDICINE INVENTORY
// =====================================

document.getElementById("medicineForm").addEventListener(
    "submit",
    function(event) {
        event.preventDefault();

        const medicine = {
            id: Date.now(),
            name: document.getElementById("medicineName").value.trim(),
            facility: document.getElementById("facilityName").value.trim(),
            quantity: Number(document.getElementById("medicineQuantity").value),
            expiry: document.getElementById("expiryDate").value,
            batch: document.getElementById("batchNumber").value.trim(),
            condition: document.getElementById("medicineCondition").value
        };

        if (medicine.quantity <= 0) {
            alert("Please enter a valid quantity.");
            return;
        }

        if (medicine.expiry < getTodayString()) {
            alert("This batch is already expired. It cannot be added as eligible stock.");
            return;
        }

        medicines.push(medicine);

        saveData();
        renderInventory();
        updateDashboard();

        this.reset();

        alert("Medicine batch added successfully!");
    }
);

function getTodayString() {
    const today = new Date();
    const year = today.getFullYear();
    const month = String(today.getMonth() + 1).padStart(2, "0");
    const day = String(today.getDate()).padStart(2, "0");

    return `${year}-${month}-${day}`;
}

function renderInventory() {
    const table = document.getElementById("inventoryTable");
    const search = document.getElementById("inventorySearch")
        .value.toLowerCase();

    const filtered = medicines.filter(function(item) {
        return item.name.toLowerCase().includes(search) ||
               item.facility.toLowerCase().includes(search);
    });

    if (filtered.length === 0) {
        table.innerHTML = `
            <tr>
                <td colspan="7">No medicine batches found.</td>
            </tr>
        `;
        return;
    }

    table.innerHTML = filtered.map(function(item) {
        return `
            <tr>
                <td>${escapeHTML(item.name)}</td>
                <td>${escapeHTML(item.facility)}</td>
                <td>${item.quantity}</td>
                <td>${escapeHTML(item.expiry)}</td>
                <td>${escapeHTML(item.batch)}</td>
                <td>${escapeHTML(item.condition)}</td>
                <td>
                    <button class="delete-btn"
                        onclick="deleteMedicine(${item.id})">
                        Delete
                    </button>
                </td>
            </tr>
        `;
    }).join("");
}

function deleteMedicine(id) {
    if (!confirm("Are you sure you want to delete this batch?")) {
        return;
    }

    medicines = medicines.filter(function(item) {
        return item.id !== id;
    });

    saveData();
    renderInventory();
    updateDashboard();
}

// =====================================
// FACILITY REQUESTS
// =====================================

document.getElementById("requestForm").addEventListener(
    "submit",
    function(event) {
        event.preventDefault();

        const request = {
            id: Date.now(),
            facility: document.getElementById("requestFacility").value.trim(),
            medicine: document.getElementById("requestMedicine").value.trim(),
            quantity: Number(document.getElementById("requestQuantity").value),
            priority: document.getElementById("requestPriority").value
        };

        if (request.quantity <= 0) {
            alert("Please enter a valid quantity.");
            return;
        }

        requests.push(request);

        saveData();
        renderRequests();
        updateDashboard();

        this.reset();

        alert("Facility request submitted!");
    }
);

function renderRequests() {
    const table = document.getElementById("requestTable");

    if (requests.length === 0) {
        table.innerHTML = `
            <tr>
                <td colspan="5">No requests available.</td>
            </tr>
        `;
        return;
    }

    table.innerHTML = requests.map(function(item) {
        return `
            <tr>
                <td>${escapeHTML(item.facility)}</td>
                <td>${escapeHTML(item.medicine)}</td>
                <td>${item.quantity}</td>
                <td>${escapeHTML(item.priority)}</td>
                <td>
                    <button class="delete-btn"
                        onclick="deleteRequest(${item.id})">
                        Delete
                    </button>
                </td>
            </tr>
        `;
    }).join("");
}

function deleteRequest(id) {
    if (!confirm("Delete this request?")) {
        return;
    }

    requests = requests.filter(function(item) {
        return item.id !== id;
    });

    saveData();
    renderRequests();
    updateDashboard();
}

// =====================================
// GREEDY ALGORITHM
// =====================================

// High-priority requests are considered first.
// For each request, eligible stock is considered
// in earliest-expiry-first order.

function greedyMatching() {
    const today = getTodayString();

    const sortedRequests = [...requests].sort(function(a, b) {
        const priority = {
            High: 3,
            Medium: 2,
            Low: 1
        };

        return priority[b.priority] - priority[a.priority];
    });

    const stock = medicines
        .filter(function(item) {
            return item.condition === "Good" &&
                   item.expiry >= today &&
                   item.quantity > 0;
        })
        .map(function(item) {
            return { ...item };
        })
        .sort(function(a, b) {
            return new Date(a.expiry) - new Date(b.expiry);
        });

    const proposals = [];

    sortedRequests.forEach(function(request) {
        let remaining = request.quantity;

        for (let i = 0; i < stock.length; i++) {
            const item = stock[i];

            const sameMedicine =
                item.name.toLowerCase() === request.medicine.toLowerCase();

            const differentFacility =
                item.facility.toLowerCase() !== request.facility.toLowerCase();

            if (sameMedicine && differentFacility && item.quantity > 0) {
                const amount = Math.min(remaining, item.quantity);

                if (amount > 0) {
                    proposals.push({
                        source: item.facility,
                        destination: request.facility,
                        medicine: item.name,
                        quantity: amount,
                        expiry: item.expiry,
                        priority: request.priority
                    });

                    item.quantity -= amount;
                    remaining -= amount;
                }
            }

            if (remaining === 0) {
                break;
            }
        }
    });

    return proposals;
}

// =====================================
// 0/1 KNAPSACK ALGORITHM
// =====================================

// Each proposed transfer is treated as one indivisible package.
// The algorithm chooses packages within the transport capacity.

function knapsack(items, capacity) {
    const n = items.length;

    const dp = Array.from(
        { length: n + 1 },
        function() {
            return Array(capacity + 1).fill(0);
        }
    );

    function getValue(item) {
        const priorityScore = {
            High: 300,
            Medium: 200,
            Low: 100
        };

        const daysLeft = Math.max(
            0,
            Math.ceil(
                (new Date(item.expiry + "T00:00:00") -
                 new Date(getTodayString() + "T00:00:00")) / 86400000
            )
        );

        return priorityScore[item.priority] +
               Math.max(0, 60 - daysLeft);
    }

    for (let i = 1; i <= n; i++) {
        const weight = items[i - 1].quantity;
        const value = getValue(items[i - 1]);

        for (let j = 0; j <= capacity; j++) {
            dp[i][j] = dp[i - 1][j];

            if (weight <= j) {
                dp[i][j] = Math.max(
                    dp[i][j],
                    value + dp[i - 1][j - weight]
                );
            }
        }
    }

    // Backtracking: find which packages were selected.
    const selected = [];
    let remainingCapacity = capacity;

    for (let i = n; i > 0; i--) {
        if (dp[i][remainingCapacity] !== dp[i - 1][remainingCapacity]) {
            selected.push(items[i - 1]);
            remainingCapacity -= items[i - 1].quantity;
        }
    }

    return selected.reverse();
}

// =====================================
// ACTIVITY SELECTION ALGORITHM
// =====================================

// Demonstration only: creates example delivery time slots.
// These are not real appointments or confirmed bookings.

function activitySelection(numberOfActivities) {
    const activities = [];

    for (let i = 0; i < numberOfActivities; i++) {
        const start = i * 2 + 1;

        activities.push({
            name: "Delivery " + (i + 1),
            start: start,
            finish: start + 1
        });
    }

    activities.sort(function(a, b) {
        return a.finish - b.finish;
    });

    const selected = [];
    let lastFinishTime = -1;

    activities.forEach(function(activity) {
        if (activity.start >= lastFinishTime) {
            selected.push(activity);
            lastFinishTime = activity.finish;
        }
    });

    return selected;
}

// =====================================
// RUN REDISTRIBUTION PLANNER
// =====================================

function runPlanner() {
    const capacity = Number(
        document.getElementById("transportCapacity").value
    );

    if (!Number.isInteger(capacity) || capacity <= 0) {
        alert("Enter a valid positive transport capacity.");
        return;
    }

    // Step 1: Greedy matching
    const proposals = greedyMatching();

    const resultBox = document.getElementById("plannerResults");

    if (proposals.length === 0) {
        resultBox.innerHTML = `
            <p>No eligible medicine matches were found.</p>
        `;

        document.getElementById("scheduleResults").innerHTML =
            "<p>No delivery proposals to schedule.</p>";

        return;
    }

    // Step 2: 0/1 Knapsack
    const selected = knapsack(proposals, capacity);

    if (selected.length === 0) {
        resultBox.innerHTML = `
            <p>No proposed package fits the transport capacity.</p>
        `;

        document.getElementById("scheduleResults").innerHTML =
            "<p>No delivery proposals to schedule.</p>";

        return;
    }

    resultBox.innerHTML = `
        <p class="success">
            ${selected.length} package(s) selected within capacity.
        </p>
        <p>Transport capacity: ${capacity} units</p>
        <p>Selected quantity:
            ${selected.reduce(function(sum, item) {
                return sum + item.quantity;
            }, 0)} units
        </p>
    `;

    selected.forEach(function(item) {
        resultBox.innerHTML += `
            <div class="result-item">
                <strong>${escapeHTML(item.medicine)}</strong>
                <p>From: ${escapeHTML(item.source)}</p>
                <p>To: ${escapeHTML(item.destination)}</p>
                <p>Quantity: ${item.quantity}</p>
                <p>Expiry: ${escapeHTML(item.expiry)}</p>
                <p>Request priority: ${escapeHTML(item.priority)}</p>
            </div>
        `;
    });

    // Step 3: Activity Selection
    const activities = activitySelection(selected.length);

    const scheduleBox = document.getElementById("scheduleResults");

    scheduleBox.innerHTML = `
        <p>Illustrative non-overlapping delivery slots:</p>
    `;

    activities.forEach(function(activity) {
        scheduleBox.innerHTML += `
            <div class="result-item">
                <strong>${escapeHTML(activity.name)}</strong>
                <p>Start slot: ${activity.start}</p>
                <p>Finish slot: ${activity.finish}</p>
            </div>
        `;
    });
}

// =====================================
// FLOYD-WARSHALL ALGORITHM
// =====================================

// Sample distances between four fictional facilities.
// 999 means there is no direct route.

function runFloydWarshall() {
    const INF = 999;

    const names = [
        "City Hospital",
        "Green Clinic",
        "Central Clinic",
        "North Hospital"
    ];

    const distance = [
        [0,   5,   10,  INF],
        [5,   0,   3,   8],
        [10,  3,   0,   2],
        [INF, 8,   2,   0]
    ];

    const n = names.length;

    // k = possible intermediate facility
    // i = starting facility
    // j = destination facility

    for (let k = 0; k < n; k++) {
        for (let i = 0; i < n; i++) {
            for (let j = 0; j < n; j++) {
                if (distance[i][k] + distance[k][j] <
                    distance[i][j]) {

                    distance[i][j] =
                        distance[i][k] + distance[k][j];
                }
            }
        }
    }

    const resultBox = document.getElementById("routeResults");

    let output = `
        <div class="table-wrapper">
        <table>
            <thead>
                <tr>
                    <th>From / To</th>
                    ${names.map(function(name) {
                        return `<th>${escapeHTML(name)}</th>`;
                    }).join("")}
                </tr>
            </thead>
            <tbody>
    `;

    for (let i = 0; i < n; i++) {
        output += `<tr><th>${escapeHTML(names[i])}</th>`;

        for (let j = 0; j < n; j++) {
            output += `<td>${distance[i][j] === INF ?
                "No route" : distance[i][j]}</td>`;
        }

        output += "</tr>";
    }

    output += `
            </tbody>
        </table>
        </div>
        <p>All distances are illustrative sample values.</p>
    `;

    resultBox.innerHTML = output;
}

// =====================================
// INITIALIZE WEBSITE
// =====================================

renderInventory();
renderRequests();
updateDashboard();

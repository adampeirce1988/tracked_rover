

/*=============================================================================*
* Configuration
*=============================================================================*/

const MAX_SELECTED_PARAMETERS = 10;

const TELEMETRY_CHART_CONFIG = {
   timeWindow: 30000, // 30s
}
const TELEMETRY_CHART_COLORS = [
    "#60A5FA", // Blue
    "#F59E0B", // Amber
    "#A78BFA", // Purple
    "#34D399", // Teal green
    "#F472B6", // Pink
    "#94A3B8", // Slate
    "#22D3EE", // Cyan
    "#FB923C", // Orange
    "#A3E635", // Lime
    "#E879F9"  // Magenta
];

let telemetryChartStartTime = null;
let telemetryChart = null; 

/*=============================================================================*
* Telemetry Parameter Mapping
*=============================================================================*/

const TELEMETRY_PARAMETER_MAP = {
    
    "ESP-32 runtime": {
        field: "esp_runtime",
        unit: "s",
        graphable: true
    },
    "ESP-32 minimum loop time": {
        field: "esp_min_loop",
        unit: "us",
        graphable: true
    },
    "ESP-32 maximum loop time": {
        field: "esp_max_loop",
        unit: "us",
        graphable: true
    },
    "ESP-32 average loop time": {
        field: "esp_avg_loop",
        unit: "us",
        graphable: true
    },
    "ESP-32-cpu-frequancy": {
        field: "esp_cpu_frq",
        unit: "MHz",
        graphable: true
    },
    "ESP-32-cpu-temp": {
        field: "esp_cpu_temp",
        unit: "°C",
        graphable: true
    },
    "ESP-32-free-heap": {
        field: "esp_free_heap",
        unit: "Bytes",
        graphable: true
    },
    "ESP-32-min-heap": {
        field: "eps_min_heap",
        unit: "Bytes",
        graphable: true
    },
    "ESP-32-max-heap": {
        field: "esp_max_mem",
        unit: "Bytes",
        graphable: true
    },
    "ESP-32 fragmentation": {
        field: "esp_frag",
        unit: "%",
        graphable: true
    },
    "Vehicle state":{
        field: "vehicle_status",
        graphField: "vehicle_status_id",
        unit:"", 
        graphable: false
    },
    "Vehicle state id":{
        field: "vehicle_status_id",
        unit: "",
        graphable: true
    },
    "Wi-Fi mode": {
        field: "wifi_mode",
        graphField: "wifi_mode_id",
        unit: "",
        graphable: false
    },
    "Wi-Fi mode id":{
        field: "wifi_mode_id",
        unit: "", 
        graphable: true 
    },
    "Wi-Fi signal": {
        field: "wifi_signal",
        unit: "dBm",
        graphable: true 
    },
    "Wi-Fi clients": {
        field: "ws_clients",
        unit: "",
        graphable: true 
    },


};


/*=============================================================================*
* Page Initialisation
*=============================================================================*/

// Initialise the Sensor Data page once the DOM is ready.
// Set up the interface, chart and telemetry subscription.

document.addEventListener("DOMContentLoaded", function() {

    console.log("data_display.js loaded sucsesfuly.");

    // load the main menu
    loadMainMenu();

    // Initialise parameter selection
    initialiseParameterSelection();

    // Initialise parameter folding
    initaliseParameterFolding()

    // Initialise the data graph
    initialiseTelemetryChart();

    // subscribe to incomming telemetry data
    subscribeTelemetry(updateLiveTelemetry);
});


/*=============================================================================*
 * Parameter Selection
 *=============================================================================*/

function initialiseParameterSelection()
{
    // Find all parameter selection check boxes
    const checkboxes = document.querySelectorAll(".parameter-row input[type='checkbox']");

    checkboxes.forEach(function(checkbox){

        // Attach change listener to each checkbox
        checkbox.addEventListener("change", function(){

            // count the currently selected parameters
            const selectedCount = document.querySelectorAll(".parameter-row input[type='checkbox']:checked").length;

            // enforce a maximum selection limit 
            if (selectedCount > MAX_SELECTED_PARAMETERS)
            {
                checkbox.checked = false;
                console.warn(`Maximum of ${MAX_SELECTED_PARAMETERS} parameters selected.`);
            }

            //update live data widget & parameter coumt 
            addAndRemoveLiveDataWidget(checkbox);
            updateParameterCount();
        
        });
    });

    // set the inital parameter count
    updateParameterCount();
}


/*=============================================================================*
 * Update Parameter Count
 ==============================================================================*/

function updateParameterCount(){

    // count the selected parameters 
    const selectedCount = document.querySelectorAll( ".parameter-row input[type='checkbox']:checked").length;

    // find the parameter count display 
    const countDisplay = document.querySelector(".parameter-count");

    // update the display if it exsists 
    if(countDisplay){
        countDisplay.textContent = `${selectedCount} / ${MAX_SELECTED_PARAMETERS} selected`;
    }
}


/*=============================================================================*
 * Parameter Folding 
 ==============================================================================*/

 function initaliseParameterFolding(){

    // Find all parameter group toggle buttons
    const toggleButtons = document.querySelectorAll(".group-toggle");

    // Attach click listeners to each button
    toggleButtons.forEach(function(button){

        
        button.addEventListener("click", function(){

            // find the assciated parameter group 
            const group = button.closest(".parameter-group");
            
            if(!group){
                return; 
            }

            // Toggle the collapsed state
            const collapsed = group.classList.toggle("collapsed");

            // update the button indicator and accessibility state
            button.textContent = collapsed ? "▶" : "▼";
            button.setAttribute("aria-expanded", String(!collapsed));
        });
    });
}



/*=============================================================================*
* Add And Remove Live Data Widgets
*=============================================================================*/

 function addAndRemoveLiveDataWidget(checkbox){

    // find the associated parameters
    const row = checkbox.closest(".parameter-row"); 

    if(!row){
        return;
    }

    // Identify the selected parameters 
    const parameterName = row.querySelector("label span")?.textContent.trim();
    const parameterValue = row.querySelector(".parameter-value")?.textContent.trim(); 

    const container = document.querySelector(".live-data-container");

    if(!container || !parameterName){
        console.log("somthing to go here");
        return; 
    }

    // Check to see if this parameter already had a widget
    const existingWidget = Array.from(container.querySelectorAll(".live-data-widget")).find(item => item.dataset.parameter === parameterName);

    // remove the parameter if the widget has been unchecekd 
    if(!checkbox.checked){

        if(existingWidget){
            existingWidget.remove(); 
        }

        // remove the dataset from the chart
        removeTelemetryChartDataset(parameterName); 

        return;
    }

    // Stop duplication of widgets 
    if(existingWidget){
        return; 
    }

    // create a new widget 
    const widget = document.createElement("div");
    widget.classList.add("live-data-widget"); 
    widget.dataset.parameter = parameterName; 

    const name = document.createElement("div");
    name.classList.add("live-data-widget-name"); 
    name.textContent = parameterName; 

    widget.addEventListener("click", function(){
        toggleTelemetryChartDataset(parameterName);
        widget.classList.toggle("graph-hidden");
    });

    const value = document.createElement("div"); 
    value.classList.add("live-data-widget-value");
    value.textContent = parameterValue || "--";

    const colouIndicator = document.createElement("div");
    colouIndicator.classList.add("live-data-widget-colour");


    widget.appendChild(name);
    widget.appendChild(value); 
    widget.appendChild(colouIndicator);

    // Add the widget to the live data panle
    container.appendChild(widget); 

    // Add the parameter to the graph 
    addTelemetryChartDataset(parameterName); 

    // get the colour assigned to the graph dataset 
    const dataset = telemetryChart.data.datasets.find(dataset => dataset.label === parameterName);

    if(dataset){
        colouIndicator.style.backgroundColor = dataset.borderColor; 
    }

}


/*=============================================================================*
 * Telemetry Update Handler
 *=============================================================================*/

function updateLiveTelemetry(telemetry){ 

    // Update the parameter selection list
    updateParameterValues(telemetry);

    // Update the selected live-data widgets
    updateLiveWidgetValues(telemetry);

    // Update the telemetry graph
    updateLiveChartData(telemetry);
}

/*=============================================================================*
 * Telemetry Update Helpers
 *=============================================================================*/

function updateLiveWidgetValues(telemetry){

    // Find all live data widgets
    const widgets = document.querySelectorAll(".live-data-widget");

    widgets.forEach(function(widget){

        // Identify the parameter
        const parameterName = widget.dataset.parameter;
        const parameterConfig = TELEMETRY_PARAMETER_MAP[parameterName];

        if(!parameterConfig){
            console.warn("Telemetry mapping not found:", parameterName);
            return;
        }

        // Retrieve the latest telemetry value
        const newValue = telemetry[parameterConfig.field];

        if(newValue === undefined || newValue === null){
            return;
        }

        // Update the widget value
        const valueDisplay = widget.querySelector(".live-data-widget-value");

        if(valueDisplay){
            valueDisplay.textContent = formatTelemetryValue(newValue, parameterConfig);
        }

    });
}

function updateParameterValues(telemetry){


    // find all parameter rows
    const rows = document.querySelectorAll(".parameter-row"); 

    rows.forEach(function(row){

        const parameterName = row.querySelector("label span")?.textContent.trim();
        
        // Find the corasponding telemetry feilds
        const parameterConfig = TELEMETRY_PARAMETER_MAP[parameterName]; 

        if(!parameterConfig){
            //console.warn("Telemetry mapping not found:", parameterName);
            return; 
        }
        
        const newValue = telemetry[parameterConfig.field];

        if(newValue === undefined || newValue === null){
            // Ignore packets that do not contain this parameter
            return; 
        }

        // update the parameter list value 
        const valueDisplay = row.querySelector(".parameter-value");

        if(valueDisplay){ 
            valueDisplay.textContent = formatTelemetryValue(newValue, parameterConfig);
        }
        
    });
    
}

function updateLiveChartData(telemetery){

    // Find all of the selected live data widgets
    const widgets = document.querySelectorAll(".live-data-widget"); 

    widgets.forEach(function(widget){
        // Identify the parameter name
        const parameterName = widget.dataset.parameter; 
        const parameterConfig = TELEMETRY_PARAMETER_MAP[parameterName]; 

        if(!parameterConfig || (!parameterConfig.graphable && !parameterConfig.graphField)){
            // Ignore all paratmers that are not graphable or dont match a name
            return; 
        }

        // Use a graph-specific field when one is defined
        const graphField = parameterConfig.graphField || parameterConfig.field;

        // Retreive the latest graph value
        const newValue = telemetery[graphField]; 

        if(newValue === undefined || newValue === null || newValue === ""){
            return; 
        }

        // Convert the number to a value 
        const numericalValue = Number(newValue);

        if(!Number.isFinite(numericalValue)){
            return; 
        }

        // Add the sample to the graph
        addTelemetryChartDataPoint(parameterName, numericalValue); 
    });

}


/*=============================================================================*
* Live Chart 
**=============================================================================*/

function initialiseTelemetryChart(){

    const canvas = document.getElementById("telemetry-chart");

    if(!canvas){
        console.error("Telemetry chart canvas not found."); 
        return; 
    }

    const ctx = canvas.getContext("2d");

    telemetryChartStartTime = Date.now(); 

    telemetryChart = new Chart(ctx, {

       type: "line",

        data: {

            // this will become time later 
            labels: [],

            // holds the data sets to be displayed
            datasets: []
        },

        options: {
            responsive: true,
            maintainAspectRatio: false,
            animation: false, 

            interaction: {
                mode: "index",
                intersect: false
            },

            plugins: {
                legend: {
                    display: true,
                    labels: {
                        color: "#9CA3AF"
                    }
                }
            },

            scales: {
                x: {

                    type: "linear",

                    title: {
                        display: true,
                        text: "Time (s)",
                        color: "#9CA3AF"
                    },

                    min: 0, 
                    max: TELEMETRY_CHART_CONFIG.timeWindow / 1000, 

                    ticks: {
                        color: "#9CA3AF"
                    },
                    grid: {
                        color: "#374151"
                    }
                },

            }

        }

    });
}

function addTelemetryChartDataset(parameterName){

    if(!telemetryChart){
        console.error("Telemetry chart not initialised.");
        return;
    }

    // Prevent duplication of datasets
    const existingDataset = telemetryChart.data.datasets.find(
        dataset => dataset.label === parameterName
    );

    if(existingDataset){
        return;
    }
    

    // Select the next color from the pallet 
    const colourIndex = telemetryChart.data.datasets.length % TELEMETRY_CHART_COLORS.length;

    const datasetColour = TELEMETRY_CHART_COLORS[colourIndex]; 

    // Find the next available Y-axis ID
    let axisIndex = 0;

    while(telemetryChart.options.scales["y_" + axisIndex]){
    axisIndex++;
    }

    const axisID = "y_" + axisIndex;

    // Add a new dataset
    telemetryChart.data.datasets.push({
        label: parameterName,
        data: [],
        yAxisID: axisID,
        borderColor: datasetColour,
        backgroundColor: datasetColour,
        borderWidth: 2,
        pointRadius: 0,
        tension: 0.2
    });

    // Create the corresponding Y-axis
    telemetryChart.options.scales[axisID] = {
        type: "linear",
        position: "left",
        display: false,
        beginAtZero: false,
    };

    telemetryChart.update();
}

function removeTelemetryChartDataset(parameterName){

    if(!telemetryChart){
         console.error("Telemetry chart not initialised.");
        return;
    }

    // Find the dataset being removed
    const dataset = telemetryChart.data.datasets.find( dataset => dataset.label === parameterName);

    if(!dataset){
        return; 
    }

    // get the accisiated Y-axis 
    const axisID = dataset.yAxisID;

    // remove the dataset 
    telemetryChart.data.datasets = telemetryChart.data.datasets.filter( item => item.label !== parameterName);

    // remove the associated Y-axis
    if(axisID){
        delete telemetryChart.options.scales[axisID];
    }

    // refresh the chart 
    telemetryChart.update();
}

function toggleTelemetryChartDataset(parameterName){

    if(!telemetryChart){
        console.error("Telemetry chart not initialised.");
        return;
    }

    const datasetIndex = telemetryChart.data.datasets.findIndex(dataset => dataset.label === parameterName);

    if(datasetIndex === -1){
        return; 
    }

    const isVisible = telemetryChart.isDatasetVisible(datasetIndex); 

    telemetryChart.setDatasetVisibility(datasetIndex, !isVisible);

    telemetryChart.update(); 

}

/*===========================
* Live Chart Data Managment 
==========================*/

function getTelemetryElapsedTime(){

    if(telemetryChartStartTime === null){
        return 0; 
    }

    const elapsedTime = Date.now() - telemetryChartStartTime; 

    return elapsedTime / 1000; 
}

function addTelemetryChartDataPoint(parameterName, value){

    if(!telemetryChart){
        console.error("Telemetry chart not initialised.");
        return;
    }

    const dataset = telemetryChart.data.datasets.find(dataset => dataset.label === parameterName); 

    if(!dataset){
        return; 
    }

    // Get elapsed time in seconds
    const elapsedTime = getTelemetryElapsedTime();

    // Calculate the rolling time window 
    const windowSeconds = TELEMETRY_CHART_CONFIG.timeWindow / 1000; 
    const oldestVisableTime = Math.max(0, elapsedTime - windowSeconds); 

    // add the new telemetery sample
    dataset.data.push({
        x: elapsedTime,
        y: Number(value)
    });

    // remove sample outside the rolling window 
    telemetryChart.data.datasets.forEach(function(chartDataset){
        chartDataset.data = chartDataset.data.filter( point => point.x >= oldestVisableTime); 
    });

    // move the X-axis with time 
    telemetryChart.options.scales.x.min = oldestVisableTime;
    telemetryChart.options.scales.x.max = Math.max(windowSeconds, elapsedTime);

    telemetryChart.update("none"); 
}


/*=============================================================================*
* Telemetry Formating
*=============================================================================*/

function formatTelemetryValue(value, parameterConfig){

    if(parameterConfig.unit){
        return `${value} ${parameterConfig.unit}`;
    }

    return value;
}
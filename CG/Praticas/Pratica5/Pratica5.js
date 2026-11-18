import * as THREE from 'three';
import { OrbitControls } from 'three/addons/controls/OrbitControls.js';

function createBaseScene(container_id) {
    // Elemento HTML com o modelo gráfico
    const container = document.getElementById(container_id);
    container.width = 512;
    container.height = 512;

    // Construtor (Renderer) do modelo gráfico
    const renderer = new THREE.WebGLRenderer({ alpha: true });
    renderer.setPixelRatio(window.devicePixelRatio);
    renderer.setSize(
        container.width,
        container.height);
    renderer.setClearColor("khaki", 0.25);
    // Ligar elemento <-> construtor
    container.appendChild(renderer.domElement);

    // Câmara para observar o modelo
    const camera = new THREE.PerspectiveCamera(
        35,       // abertura
        container.width / container.height,  // proporção largura/altura
        0.1,      // corte perto
        10000     // corte longe
    );
    camera.position.set(-1.5, 0, 20);

    // Controlos da câmara
    const controls = new OrbitControls(
        camera,
        renderer.domElement);

    // Cena do modelo (raiz)
    const scene = new THREE.Scene();
    scene.background = new THREE.Color(0x000000)
    // Orientar a câmara para a cena
    camera.lookAt(scene.position);

    let geometry = new THREE.PlaneGeometry(2, 2);
    // Um material (cor)
    let material = new THREE.MeshLambertMaterial({ color: "white" });
    // Um objecto gráfico (geometria + material)
    let mesh = new THREE.Mesh(geometry, material);
    // Ligar cena <-> objecto gráfica
    mesh.rotation.x = -Math.PI / 2
    mesh.position.set(0, -0.5, 0);
    scene.add(mesh);

    geometry = new THREE.ConeGeometry(0.2,1);
    material = new THREE.MeshLambertMaterial({ color: "blue" });
    mesh = new THREE.Mesh(geometry, material);
    mesh.position.set(0,0,0)
    scene.add(mesh);

    geometry = new THREE.BoxGeometry(0.5,0.5,0.5);
    material = new THREE.MeshLambertMaterial({ color: "red" });
    mesh = new THREE.Mesh(geometry, material);
    mesh.position.set(0.5, -0.25, 0 )
    scene.add(mesh);

    return { scene, camera, renderer, controls };
}

export function ambient(container_id) {
    const { scene, camera, renderer, controls } = createBaseScene(container_id);

    // Uma luz
    const light = new THREE.AmbientLight("white", 1);
    // Ligar cena <-> luz
    scene.add(light);

    // Processo da animação
    function animate() {
        controls.update();					// Atualizar os controlos
        renderer.render(scene, camera);		// Construir a cena atualizada
    }

    renderer.setAnimationLoop(animate);	// Ligar animação <-> construtor
}

export function directional(container_id) {
    const { scene, camera, renderer, controls } = createBaseScene(container_id);

    // Uma luz
    const light = new THREE.DirectionalLight( "white", 1 );
    light.position.set( -5, -10, -7.5 );
    light.target.position.set(0, 0, 0);
    // Ligar cena <-> luz
    scene.add(light);

    // Processo da animação
    function animate() {
        controls.update();					// Atualizar os controlos
        renderer.render(scene, camera);		// Construir a cena atualizada
    }

    renderer.setAnimationLoop(animate);	// Ligar animação <-> construtor
}


export function point(container_id) {
    const { scene, camera, renderer, controls } = createBaseScene(container_id);

    // Uma luz
    const light = new THREE.PointLight( "white", 1, 100 );
    light.position.set( -0.5, 0, 0 );
    // Ligar cena <-> luz
    scene.add(light);

    // Processo da animação
    function animate() {
        controls.update();					// Atualizar os controlos
        renderer.render(scene, camera);		// Construir a cena atualizada
    }

    renderer.setAnimationLoop(animate);	// Ligar animação <-> construtor
}


export function spot(container_id) {
    const { scene, camera, renderer, controls } = createBaseScene(container_id);

    // Uma luz
    const light = new THREE.SpotLight("white");
    light.position.set( 0, 6, 0 );
    light.target.position.set(0, 0, 0);
    light.castShadow = true;
    light.shadow.mapSize.width = 1024;
    light.shadow.mapSize.height = 1024;
    light.shadow.camera.near = 500;
    light.shadow.camera.far = 4000;
    light.shadow.camera.fov = 10;

    // Ligar cena <-> luz
    scene.add(light);
    scene.add(light.target);

    // Processo da animação
    function animate() {
        controls.update();					// Atualizar os controlos
        renderer.render(scene, camera);		// Construir a cena atualizada
    }

    renderer.setAnimationLoop(animate);	// Ligar animação <-> construtor
}

